#include "MerkleProof.h"

#include "Crypto.h"

bool MerkleProof::verify_proof(const std::string& tx_id, const std::vector<ProofStep>& proof, const std::string& root)
{
    std::string hash = tx_id;
    for (ProofStep step : proof)
    {
        std::string new_hash = step.sibling_on_left ? step.sibling_hash + hash : hash + step.sibling_hash;

        hash = Crypto::sha256_hex(new_hash);
    }

    return hash == root;
}
