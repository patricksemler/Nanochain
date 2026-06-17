#pragma once

#include <cstdint>
#include <ctime>
#include <string>

class Transaction
{
    public:
        Transaction(const std::string& from, const std::string& to, int64_t amount);

        const std::string& get_from_address() const;
        const std::string& get_to_address() const;
        int64_t get_amount() const;
        const std::string& get_id() const;

        std::string to_string() const;

        void set_signature(const std::string& signature, const std::string& public_key);
        bool has_valid_signature() const;

    private:
        std::string _from;
        std::string _to;
        int64_t _amount;
        time_t _timestamp;
        std::string _id;

        std::string _signature;
        std::string _public_key;
};
