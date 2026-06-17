#include <sstream>
#include "Block.h"
#include "Crypto.h"
#include "MerkleProof.h"
#include "Transaction.h"

Block::Block(uint32_t index, const std::vector<Transaction>& transactions) : _index(index), _transactions(transactions)
{
    _nonce = -1;
    _time = time(nullptr);
    _merkle_root = compute_merkle_root();
}

const std::vector<Transaction>& Block::get_transactions() const
{
    return _transactions;
}

const std::string& Block::get_hash() const
{
    return _hash;
}

const std::string& Block::get_merkle_root() const
{
    return _merkle_root;
}

void Block::mine_block(uint32_t difficulty)
{
    std::string target(difficulty, '0');
    std::string hash;

    do
    {
        ++_nonce;
        hash = compute_hash();
    }
    while (hash.substr(0, difficulty) != target);

    _hash = hash;

    std::cout << "Block mined: " << _hash << std::endl;
}

bool Block::verify() const
{
    return _hash == compute_hash();
}

static void put(std::stringstream& ss, const std::string& field)
{
    ss << field.size() << ":" << field;
}

std::string Block::compute_hash() const
{
    std::stringstream ss;
    put(ss, std::to_string(_index));
    put(ss, std::to_string(_time));
    put(ss, std::to_string(_nonce));
    put(ss, prev_hash);
    put(ss, _merkle_root);

    return Crypto::sha256_hex(ss.str());
}

std::vector<std::string> Block::leaf_hashes() const
{
    std::vector<std::string> hashes;
    for (const Transaction& t : _transactions)
    {
        hashes.push_back(t.get_id());
    }

    return hashes;
}

static void pad_if_odd(std::vector<std::string>& layer)
{
    if (layer.size() % 2 == 1)
    {
        layer.push_back(layer.back());
    }
}

static std::vector<std::string> pair_up(const std::vector<std::string>& layer)
{
    std::vector<std::string> next_layer;
    for (size_t i = 0; i < layer.size(); i += 2)
    {
        next_layer.push_back(Crypto::sha256_hex(layer.at(i) + layer.at(i + 1)));
    }

    return next_layer;
}

std::string Block::compute_merkle_root() const
{
    if (_transactions.size() == 0)
    {
        return Crypto::sha256_hex("");
    }

    std::vector<std::string> layer = leaf_hashes();

    while (layer.size() > 1)
    {
        pad_if_odd(layer);
        layer = pair_up(layer);
    }

    return layer.front();
}

std::vector<ProofStep> Block::get_proof(const std::string& tx_id) const
{
    std::vector<ProofStep> proof;
    size_t index;
    bool found = false;
    for (size_t i = 0; i < _transactions.size(); ++i)
    {
        const Transaction& t = _transactions.at(i);

        if (t.get_id() == tx_id)
        {
            index = i;
            found = true;
            break;
        }
    }

    if (!found)
    {
        return {};
    }

    std::vector<std::string> layer = leaf_hashes();

    while (layer.size() > 1)
    {
        pad_if_odd(layer);

        bool sibling_on_left = index % 2 == 1;
        size_t sibling_index = sibling_on_left ? index - 1 : index + 1;
        proof.push_back({layer.at(sibling_index), sibling_on_left});
        index /= 2;

        layer = pair_up(layer);
    }

    return proof;
}
