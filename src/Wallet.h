#pragma once

#include <string>

#include "Transaction.h"

class Wallet
{
    public:
        Wallet();

        const std::string& get_public_key() const;
        const std::string& get_address() const;

        void sign(Transaction& tx) const;

    private:
        std::string _private_key;
        std::string _public_key;
        std::string _address;
};