#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include "Block.h"

Block::Block(uint32_t index, const std::string& data) : _index(index), _data(data)
{
    _nonce = -1;
    _time = time(nullptr);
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

std::string Block::compute_hash() const
{
    std::stringstream ss;
    ss << _index << _time << _data << _nonce << prev_hash;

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