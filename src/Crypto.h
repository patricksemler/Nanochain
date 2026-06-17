#pragma once
#include <string>
#include <utility>
#include <vector>

class Crypto
{
    public:
        static std::string sha256_hex(const std::string& input);
        
        static std::pair<std::string, std::string> generate_key_pair();
        static std::string sign(const std::string& private_key_pem, const std::string& message);
        static bool verify(const std::string& public_key_pem, const std::string& message, const std::string& hex_signature);

        static std::string to_hex(const unsigned char* data, size_t len);
        static std::vector<unsigned char> from_hex(const std::string& hex);
};