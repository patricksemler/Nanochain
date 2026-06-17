#include "Blockchain.h"

#include <unordered_map>
#include <queue>
#include <vector>

#include "State.h"

Blockchain::Blockchain()
{
    Block genesis(0, "", {}, 20);
    add_block(genesis);
}

bool Blockchain::add_transaction(Transaction tx)
{
    if (!tx.has_valid_signature())
    {
        return false;
    }

    if (tx.is_coinbase())
    {
        return false;
    }

    const std::string& address = tx.get_from_address();

    int64_t balance = get_balance(address) + net_change(_pending[address], address);
    if (balance < tx.get_amount() + tx.get_fee())
    {
        return false;
    }

    if (get_next_nonce(address) != tx.get_nonce())
    {
        return false;
    }

    _pending[address].push_back(tx);
    return true;
}

uint32_t Blockchain::retarget(int64_t actual, int64_t expected, uint32_t current, uint32_t min_difficulty)
{
    if (actual < expected)
    {
        return current + 1;
    }

    if (actual > expected && current > min_difficulty)
    {
        return current - 1;
    }

    return current;
}

uint32_t Blockchain::difficulty_for(uint32_t height) const
{
    uint32_t window = 10;
    int64_t target_time_seconds = 1;
    uint32_t min_difficulty = 16;

    const Block& prev_block = _chain.at(height - 1);
    uint32_t current = prev_block.get_difficulty();

    if (height <= window) return current;

    int64_t actual = prev_block.get_time() - _chain.at(height - 1 - window).get_time();
    int64_t expected = window * target_time_seconds;

    return retarget(actual, expected, current, min_difficulty);
}

uint32_t Blockchain::next_difficulty() const
{
    return difficulty_for(_chain.size());
}


void Blockchain::mine_pending_transactions(const std::string& address)
{
    std::priority_queue<std::pair<int64_t, std::string>> candidates;
    for (const auto& [sender, txs] : _pending)
    {
        if (!txs.empty())
        {
            candidates.push({txs.front().get_fee(), sender});
        }
    }

    std::unordered_map<std::string, size_t> consumed;
    std::vector<Transaction> selected;
    while (selected.size() < 20 && !candidates.empty())
    {
        std::string sender = candidates.top().second;
        candidates.pop();

        size_t index = consumed[sender];
        selected.push_back(_pending[sender][index]);
        ++consumed[sender];

        if (consumed[sender] < _pending[sender].size())
        {
            const Transaction& next = _pending[sender][consumed[sender]];
            candidates.push({next.get_fee(), sender});
        }
    }

    uint32_t height = static_cast<uint32_t>(_chain.size());
    int64_t reward_amount = State::subsidy(height) + State::total_fees(selected);
    Transaction reward = Transaction::coinbase(address, reward_amount, height);

    std::vector<Transaction> txs;
    txs.push_back(reward);
    txs.insert(txs.end(), selected.begin(), selected.end());

    Block to_add(height, get_last_block().get_hash(), txs, next_difficulty());
    add_block(to_add);
    _state.apply(to_add, height);

    for (const auto& [sender, count] : consumed)
    {
        std::vector<Transaction>& list = _pending[sender];
        list.erase(list.begin(), list.begin() + count);

        if (list.empty())
        {
            _pending.erase(sender);
        }
    }
}

int64_t Blockchain::get_balance(const std::string& address) const
{
    return _state.balance(address);
}

int64_t Blockchain::get_next_nonce(const std::string& address) const
{
    int64_t nonce = _state.nonce(address);

    auto it = _pending.find(address);
    if (it != _pending.end())
    {
        nonce += it->second.size();
    }

    return nonce;
}

bool Blockchain::is_valid() const
{    
    if (_chain.empty() || _chain.at(0).get_difficulty() != 20) return false;

    State fresh;

    for (size_t i = 1; i < _chain.size(); ++i)
    {
        const Block& curr_block = _chain.at(i);
        const Block& prev_block = _chain.at(i - 1);

        if (!curr_block.verify()) return false;
        if (curr_block.get_prev_hash() != prev_block.get_hash()) return false;
        if (curr_block.get_time() < prev_block.get_time() || curr_block.get_time() > time(nullptr) + 7200) return false;
        if (curr_block.get_difficulty() != difficulty_for(i)) return false;

        if (!fresh.apply(curr_block, i)) return false;
    }

    return true;
}

void Blockchain::add_block(Block& block)
{
    block.mine_block();
    _chain.push_back(block);
}

int64_t Blockchain::net_change(const std::vector<Transaction>& txs, const std::string& address)
{
    int64_t delta = 0;

    for (const Transaction& tx : txs)
    {
        if (tx.get_from_address() == address)
        {
            delta -= (tx.get_amount() + tx.get_fee());
        }

        if (tx.get_to_address() == address)
        {
            delta += tx.get_amount();
        }
    }

    return delta;
}

Block Blockchain::get_last_block() const
{
    return _chain.back();
}
