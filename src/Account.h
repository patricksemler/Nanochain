#pragma once

#include "Blockchain.h"
#include "Wallet.h"

class Account
{
    public:
        Account(Wallet& wallet, Blockchain& chain);

        Transaction send(const std::string& to, int64_t amount, int64_t fee);
        int64_t get_balance() const;

    private:
        Wallet& _wallet;
        Blockchain& _chain;
};