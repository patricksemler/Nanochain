#include "State.h"

int64_t State::balance(const std::string& address) const
{
    auto it = _accounts.find(address);
    if (it == _accounts.end()) return 0;
    return it->second.balance;
}

int64_t State::nonce(const std::string& address) const
{
    auto it = _accounts.find(address);
    if (it == _accounts.end()) return 0;
    return it->second.nonce;
}

bool State::apply(const Block& block, uint32_t height)
{
    const auto& txs = block.get_transactions();
    if (txs.empty() || !txs.at(0).is_coinbase()) return false;

    for (size_t j = 1; j < txs.size(); ++j)
    {
        const Transaction& tx = txs.at(j);
        if (tx.is_coinbase()) return false;
        if (!tx.has_valid_signature()) return false;

        const std::string& from = tx.get_from_address();

        if (tx.get_nonce() != _accounts[from].nonce) return false;
        int64_t cost = tx.get_amount() + tx.get_fee();
        if (_accounts[from].balance < cost) return false;

        _accounts[from].balance -= cost;
        _accounts[tx.get_to_address()].balance += tx.get_amount();
        ++_accounts[from].nonce;
    }

    if (subsidy(height) + total_fees(txs) != txs.at(0).get_amount()) return false;
    _accounts[txs.at(0).get_to_address()].balance += txs.at(0).get_amount();

    return true;
}

int64_t State::subsidy(uint32_t height)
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

int64_t State::total_fees(const std::vector<Transaction>& txs)
{
    int64_t fees = 0;

    for (const Transaction& tx : txs)
    {
        fees += tx.get_fee();
    }

    return fees;
}