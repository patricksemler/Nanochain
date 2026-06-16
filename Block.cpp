#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include "Block.h"
#include "Transaction.h"

Block::Block(uint32_t index, const std::vector<Transaction>& transactions) : _index(index), _transactions(transactions)
{
    _nonce = -1;
    _time = time(nullptr);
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
    } while (hash.substr(0, difficulty) != target);

    _hash = hash;

    std::cout << "Block mined: " << _hash << std::endl;
}

bool Block::verify() const
{
    return _hash == compute_hash();
}

std::string Block::compute_hash() const
{
    std::stringstream ss;
    ss << _index << _time << _nonce << prev_hash;

    for (Transaction t : _transactions)
    {
        ss << t.to_string();
    }

    std::string input = ss.str();

    unsigned char digest[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(input.c_str()), input.size(), digest);

    std::stringstream hex;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i)
    {
        hex << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(digest[i]);
    }

    return hex.str();
}