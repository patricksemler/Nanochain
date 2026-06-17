#pragma once

#include <cstdint>
#include <ctime>
#include <string>

enum class TransactionType { Transfer, Coinbase };

class Transaction
{
    public:
        Transaction(const std::string& from, const std::string& to, int64_t amount, int64_t fee, int64_t nonce);
        static Transaction coinbase(const std::string& to, int64_t amount, uint32_t height);

        const std::string& get_from_address() const;
        const std::string& get_to_address() const;
        int64_t get_amount() const;
        int64_t get_fee() const;
        const std::string& get_id() const;
        int64_t get_nonce() const;
        bool is_coinbase() const;

        std::string to_string() const;

        void set_signature(const std::string& signature, const std::string& public_key);
        bool has_valid_signature() const;

    private:
        Transaction(TransactionType type, const std::string& from, const std::string& to, int64_t amount, int64_t fee, int64_t nonce, uint32_t height);

        TransactionType _type;
        std::string _from;
        std::string _to;
        int64_t _amount;
        int64_t _fee;
        time_t _timestamp;
        std::string _id;
        int64_t _nonce;
        uint32_t _height;

        std::string _signature;
        std::string _public_key;
};
