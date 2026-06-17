#include "Block.h"

#include <sstream>

#include "Crypto.h"
#include "MerkleProof.h"
#include "Transaction.h"

static void put(std::stringstream& ss, const std::string& field)
{
    ss << field.size() << ":" << field;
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

Block::Block(uint32_t index, std::string prev_hash, const std::vector<Transaction>& transactions, uint32_t difficulty) : _prev_hash(prev_hash), _index(index), _transactions(transactions), _difficulty(difficulty)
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

const std::string& Block::get_prev_hash() const
{
    return _prev_hash;
}

const std::string& Block::get_merkle_root() const
{
    return _merkle_root;
}

uint32_t Block::get_difficulty() const
{
    return _difficulty;
}

time_t Block::get_time() const
{
    return _time;
}

std::vector<ProofStep> Block::get_proof(const std::string& tx_id) const
{
    std::vector<ProofStep> proof;
    size_t index;
    bool found = false;
    for (size_t i = 0; i < _transactions.size(); ++i)
    {
        const Transaction& tx = _transactions.at(i);

        if (tx.get_id() == tx_id)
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

static uint32_t leading_zero_bits(const std::string& hex)
{
    uint32_t bits = 0;
    for (char c : hex)
    {
        int v = (c <= '9') ? c - '0' : c - 'a' + 10;
        if (v == 0) { bits += 4; continue; }
        if (v < 2) bits += 3;
        else if (v < 4) bits += 2;
        else if (v < 8) bits += 1;
        break;
    }
    return bits;
}

void Block::mine_block()
{
    std::string hash;

    do
    {
        ++_nonce;
        hash = compute_hash();
    }
    while (leading_zero_bits(hash) < _difficulty);

    _hash = hash;

    std::cout << "Block mined: " << _hash << std::endl;
}

bool Block::verify() const
{
    return _hash == compute_hash() && leading_zero_bits(_hash) >= _difficulty && _merkle_root == compute_merkle_root();
}

std::string Block::compute_hash() const
{
    std::stringstream ss;
    put(ss, std::to_string(_index));
    put(ss, std::to_string(_time));
    put(ss, std::to_string(_nonce));
    put(ss, std::to_string(_difficulty));
    put(ss, _prev_hash);
    put(ss, _merkle_root);

    return Crypto::sha256_hex(ss.str());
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

std::vector<std::string> Block::leaf_hashes() const
{
    std::vector<std::string> hashes;
    for (const Transaction& tx : _transactions)
    {
        hashes.push_back(tx.get_id());
    }

    return hashes;
}
