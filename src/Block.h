#pragma once

#include <cstdint>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

#include "MerkleProof.h"
#include "Transaction.h"

class Block
{
    public:
        Block(uint32_t index, std::string prev_hash, const std::vector<Transaction>& transactions, uint32_t difficulty);

        const std::vector<Transaction>& get_transactions() const;
        const std::string& get_hash() const;
        const std::string& get_prev_hash() const;
        const std::string& get_merkle_root() const;
        time_t get_time() const;
        uint32_t get_difficulty() const;
        std::vector<ProofStep> get_proof(const std::string& tx_id) const;

        void mine_block();
        bool verify() const;

    private:
        std::string compute_hash() const;
        std::string compute_merkle_root() const;
        std::vector<std::string> leaf_hashes() const;

        std::string _prev_hash;
        uint32_t _index;
        int64_t _nonce;
        std::vector<Transaction> _transactions;
        std::string _hash;
        time_t _time;
        std::string _merkle_root;
        uint32_t _difficulty;
};
