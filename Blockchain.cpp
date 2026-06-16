#include <vector>
#include "Blockchain.h"

Blockchain::Blockchain(uint32_t difficulty, int64_t reward) : _difficulty(difficulty), _reward(reward)
{
    // Genesis Block
    add_block(Block(0, {}));
}

void Blockchain::add_block(Block b)
{
    if (_chain.size() > 0)
    {
        b.prev_hash = get_last_block().get_hash();
    }

    b.mine_block(_difficulty);
    _chain.push_back(b);
}

bool Blockchain::add_transaction(Transaction tx)
{
    if (!tx.has_valid_signature())
    {
        return false;
    }

    const std::string& address = tx.get_from_address();
    if (address != "network")
    {
        int64_t balance = get_balance(address) + net_change(_pending, address);
        if (balance < tx.get_amount())
        {
            return false;
        }
    }

    _pending.push_back(tx);
    return true;
}

void Blockchain::mine_pending_transactions(const std::string& address)
{
    Transaction miner_reward = Transaction("network", address, _reward);

    _pending.push_back(miner_reward);
    add_block(Block(_chain.size(), _pending));
    _pending.clear();
}

int64_t Blockchain::get_balance(const std::string& address) const
{
    int64_t balance = 0;

    for (const Block& b: _chain)
    {
        balance += net_change(b.get_transactions(), address);
    }

    return balance;
}

int64_t Blockchain::net_change(const std::vector<Transaction>& txs, const std::string& address)
{
    int64_t delta = 0;

    for (const Transaction& t: txs)
    {
        if (t.get_from_address() == address)
        {
            delta -= t.get_amount();
        }

        if (t.get_to_address() == address)
        {
            delta += t.get_amount();
        }
    }

    return delta;
}

bool Blockchain::is_valid() const
{
    for (size_t i = 1; i < _chain.size(); ++i)
    {
        Block curr_block = _chain.at(i);
        Block prev_block = _chain.at(i - 1);
        
        bool verified = curr_block.verify();
        bool prev_match = curr_block.prev_hash == prev_block.get_hash();

        if (!verified || !prev_match) return false;
    }

    return true;
}

Block Blockchain::get_last_block() const
{
    return _chain.back();
}