#pragma once

#include <cstdint>
#include <string>

class Transaction
{
    public:
        Transaction(const std::string& from, const std::string& to, int64_t amount);

        const std::string& get_to_address() const;
        const std::string& get_from_address() const;
        int64_t get_amount() const;

        std::string to_string() const;

    private:
        std::string _from;
        std::string _to;
        int64_t _amount;
};