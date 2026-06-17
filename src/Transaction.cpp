#include "Transaction.h"

#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Crypto.h"

Transaction::Transaction(const std::string& from, const std::string& to, int64_t amount) : _from(from), _to(to), _amount(amount)
{
    if (amount <= 0) throw std::invalid_argument("amount must be positive");
    if (from.empty() || to.empty()) throw std::invalid_argument("addresses required");

    _timestamp = time(nullptr);
    _id = Crypto::sha256_hex(to_string());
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

const std::string& Transaction::get_id() const
{
    return _id;
}

std::string Transaction::to_string() const
{
    std::stringstream ss;
    ss << _from << "->" << _to << ":" << _amount << "@" << _timestamp;

    return ss.str();
}

void Transaction::set_signature(const std::string& signature, const std::string& public_key)
{
    _signature = signature;
    _public_key = public_key;
}

bool Transaction::has_valid_signature() const
{
    if (_from == "network")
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
