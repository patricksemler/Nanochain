#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>

#include "Block.h"

class Blockchain
{
    public:
        Blockchain();

        bool add_transaction(Transaction tx);
        void mine_pending_transactions(const std::string& address);

        int64_t get_balance(const std::string& address) const;
        int64_t get_next_nonce(const std::string& address) const;
        bool is_valid() const;

    private:
        void add_block(Block block);
        static int64_t subsidy(uint32_t height);
        static int64_t net_change(const std::vector<Transaction>& txs, const std::string& address);
        static int64_t total_fees(const std::vector<Transaction>& txs);
        Block get_last_block() const;

        std::vector<Block> _chain;
        std::unordered_map<std::string, std::vector<Transaction>> _pending;
};