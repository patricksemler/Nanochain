#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>
#include "Transaction.h"

Transaction::Transaction(const std::string& from, const std::string& to, int64_t amount) : _from(from), _to(to), _amount(amount)
{
    if (amount <= 0) throw std::invalid_argument("amount must be positive");
    if (from.empty() || to.empty()) throw std::invalid_argument("addresses required");
}

std::string Transaction::to_string() const
{
    std::stringstream ss;
    ss << _from << "->" << _to << ":" << _amount;

    return ss.str();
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