#pragma once
#include <cstdint>
#include <ctime>
#include <string>
#include <iostream>
#include <vector>
#include "MerkleProof.h"
#include "Transaction.h"

class Block
{
    public:
        std::string prev_hash;

        Block(uint32_t index, const std::vector<Transaction>& transactions);

        const std::vector<Transaction>& get_transactions() const;

        const std::string& get_hash() const;

        std::vector<ProofStep> get_proof(const std::string& tx_id) const;

        const std::string& get_merkle_root() const;

        void mine_block(uint32_t difficulty);

        bool verify() const;

    private:
        uint32_t _index;
        int64_t _nonce;
        std::vector<Transaction> _transactions;
        std::string _hash;
        time_t _time;
        std::string _merkle_root;

        std::string compute_hash() const;

        std::string compute_merkle_root() const;

        std::vector<std::string> leaf_hashes() const;
};