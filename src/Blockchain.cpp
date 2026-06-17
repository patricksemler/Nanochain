#include "Blockchain.h"

#include <unordered_map>
#include <queue>
#include <vector>

Blockchain::Blockchain()
{
    // Genesis Block
    add_block(Block(0, "", {}, 20));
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

int64_t Blockchain::subsidy(uint32_t height)
{
    const int64_t halving_interval = 10;
    const int64_t reward_amount = 50;

    uint32_t halvings = height / halving_interval;

    if (halvings >= 63)
    {
        return 0;
    }

    return reward_amount >> halvings;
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

uint32_t Blockchain::next_difficulty() const
{
    uint32_t window = 10;
    int64_t target_time_seconds = 1;
    uint32_t min_difficulty = 16;

    uint32_t current = get_last_block().get_difficulty();
    if (_chain.size() <= window) return current;

    int64_t actual = get_last_block().get_time() - _chain.at(_chain.size() - 1 - window).get_time();
    int64_t expected = window * target_time_seconds;

    return retarget(actual, expected, current, min_difficulty);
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
    int64_t reward_amount = subsidy(height) + total_fees(selected);
    Transaction reward = Transaction::coinbase(address, reward_amount, height);

    std::vector<Transaction> txs;
    txs.push_back(reward);
    txs.insert(txs.end(), selected.begin(), selected.end());

    add_block(Block(height, get_last_block().get_hash(), txs, next_difficulty()));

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
    int64_t balance = 0;

    for (const Block& block : _chain)
    {
        balance += net_change(block.get_transactions(), address);
    }

    return balance;
}

int64_t Blockchain::get_next_nonce(const std::string& address) const
{
    int64_t nonce = 0;

    for (const Block& block : _chain)
    {
        for (const Transaction& tx : block.get_transactions())
        {
            if (tx.get_from_address() == address)
            {
                ++nonce;
            }
        }
    }

    auto it = _pending.find(address);
    if (it != _pending.end())
    {
        nonce += it->second.size();
    }

    return nonce;
}

int64_t Blockchain::total_fees(const std::vector<Transaction>& txs)
{
    int64_t fees = 0;

    for (const Transaction& tx : txs)
    {
        fees += tx.get_fee();
    }

    return fees;
}

bool Blockchain::is_valid() const
{
    std::unordered_map<std::string, int64_t> expected_nonce;
    
    for (size_t i = 1; i < _chain.size(); ++i)
    {
        const Block& curr_block = _chain.at(i);
        const Block& prev_block = _chain.at(i - 1);

        bool verified = curr_block.verify();
        bool prev_match = curr_block.get_prev_hash() == prev_block.get_hash();

        if (!verified || !prev_match) return false;

        const auto& txs = curr_block.get_transactions();
        if (txs.empty() || !txs.at(0).is_coinbase()) return false;

        for (size_t j = 1; j < txs.size(); ++j)
        {
            const Transaction& tx = txs.at(j);
            if (tx.is_coinbase()) return false;

            const std::string& from = tx.get_from_address();
            if (tx.get_nonce() != expected_nonce[from])
            {
                return false;
            }

            ++expected_nonce[from];
        }

        if (subsidy(static_cast<uint32_t>(i)) + total_fees(txs) != txs.at(0).get_amount()) return false;
    }

    return true;
}

void Blockchain::add_block(Block block)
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
