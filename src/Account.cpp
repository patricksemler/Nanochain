#include "Account.h"
#include "Blockchain.h"
#include "Wallet.h"

Account::Account(Wallet& wallet, Blockchain& chain) : _wallet(wallet), _chain(chain) {}

Transaction Account::send(const std::string& to, int64_t amount, int64_t fee)
{
    std::string from = _wallet.get_address();
    int64_t nonce = _chain.get_next_nonce(from);

    Transaction tx(from, to, amount, fee, nonce);
    _wallet.sign(tx);
    _chain.add_transaction(tx);

    return tx;
}

int64_t Account::get_balance() const
{
    return _chain.get_balance(_wallet.get_address());
}