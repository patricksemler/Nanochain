#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "Block.h"

struct AccountState
{
    int64_t balance = 0;
    int64_t nonce = 0;
};

class State
{
    public:
        int64_t balance(const std::string& address) const;
        int64_t nonce(const std::string& address) const;
        bool apply(const Block& block, uint32_t height);

        static int64_t subsidy(uint32_t height);
        static int64_t total_fees(const std::vector<Transaction>& txs);
    private:
        std::unordered_map<std::string, AccountState> _accounts;
};