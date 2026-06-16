#pragma once
#include <cstdint>
#include <vector>
#include "Block.h"

class Blockchain
{
    public:
        Blockchain(uint32_t difficulty = 5, int64_t reward = 100);

        bool add_transaction(Transaction tx);

        void mine_pending_transactions(const std::string& address);

        int64_t get_balance(const std::string& address) const;

        bool is_valid() const;

    private:
        uint32_t _difficulty;
        int64_t _reward;
        std::vector<Block> _chain;
        std::vector<Transaction> _pending;

        void add_block(Block b);

        static int64_t net_change(const std::vector<Transaction>& txs, const std::string& address);

        Block get_last_block() const;
};