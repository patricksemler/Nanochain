#include "Transaction.h"

#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Crypto.h"

Transaction::Transaction(TransactionType type, const std::string& from, const std::string& to, int64_t amount, int64_t fee, int64_t nonce, uint32_t height) : _type(type), _from(from), _to(to), _amount(amount), _fee(fee), _nonce(nonce), _height(height)
{
    if (_type == TransactionType::Transfer && _amount <= 0)
    {
        throw std::invalid_argument("amount must be positive");
    }

    if (_type == TransactionType::Coinbase && _amount < 0)
    {
        throw std::invalid_argument("amount must be positive or 0");
    }

    if (_fee < 0)
    {
        throw std::invalid_argument("fee must be positive or 0");
    }

    if (_to.empty())
    {
        throw std::invalid_argument("recipient address required");
    }

    if (_type == TransactionType::Transfer && _from.empty())
    {
        throw std::invalid_argument("sender address required");
    }

    _timestamp = time(nullptr);
    _id = Crypto::sha256_hex(to_string());
}

Transaction::Transaction(const std::string& from, const std::string& to, int64_t amount, int64_t fee, int64_t nonce) : Transaction(TransactionType::Transfer, from, to, amount, fee, nonce, 0) {}

Transaction Transaction::coinbase(const std::string& to, int64_t amount, uint32_t height)
{
    return Transaction(TransactionType::Coinbase, "", to, amount, 0, 0, height);
}

const std::string& Transaction::get_from_address() const
{
    return _from;
}

const std::string& Transaction::get_to_address() const
{
    return _to;
}

int64_t Transaction::get_amount() const
{
    return _amount;
}

int64_t Transaction::get_fee() const
{
    return _fee;
}

const std::string& Transaction::get_id() const
{
    return _id;
}

int64_t Transaction::get_nonce() const
{
    return _nonce;
}

bool Transaction::is_coinbase() const
{
    return _type == TransactionType::Coinbase;
}

std::string Transaction::to_string() const
{
    std::stringstream ss;

    if (_type == TransactionType::Coinbase)
    {
        ss << "coinbase:" << _to << ":" << _amount << "@" << _timestamp << "#" << _height;
    }
    else
    {
        ss << _from << ":" << _nonce << "->" << _to << ":" << _amount << ":" << _fee << "@" << _timestamp;
    }

    return ss.str();
}

void Transaction::set_signature(const std::string& signature, const std::string& public_key)
{
    _signature = signature;
    _public_key = public_key;
}

bool Transaction::has_valid_signature() const
{
    if (is_coinbase())
    {
        return true;
    }

    if (_signature.empty() || _public_key.empty())
    {
        return false;
    }

    if (Crypto::sha256_hex(_public_key) != _from)
    {
        return false;
    }

    return Crypto::verify(_public_key, to_string(), _signature);
}
