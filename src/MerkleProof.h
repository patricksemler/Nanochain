#pragma once

#include <string>
#include <vector>

struct ProofStep
{
    std::string sibling_hash;
    bool sibling_on_left;
};

class MerkleProof
{
    public:
        static bool verify_proof(const std::string& tx_id, const std::vector<ProofStep>& proof, const std::string& root);
};
