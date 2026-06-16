#include <sstream>
#include "Block.h"
#include "Crypto.h"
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

std::string Block::get_hash() const
{
    return _hash;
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

std::string Block::compute_merkle_root() const
{
    if (_transactions.size() == 0)
    {
        return Crypto::sha256_hex("");
    }

    std::vector<std::string> layer;
    for (const Transaction& t : _transactions)
    {
        layer.push_back(t.get_id());
    }

    while (layer.size() > 1)
    {
        if (layer.size() % 2 == 1)
        {
            layer.push_back(layer.back());
        }

        std::vector<std::string> next_layer;
        for (size_t i = 0; i < layer.size(); i += 2)
        {
            next_layer.push_back(Crypto::sha256_hex(layer.at(i) + layer.at(i + 1)));
        }

        layer = std::move(next_layer);
    }

    return layer.front();
}