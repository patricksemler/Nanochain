#include "Crypto.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <openssl/evp.h>
#include <openssl/pem.h>

static std::string bio_to_string(BIO* bio)
{
    char* data = nullptr;
    long len = BIO_get_mem_data(bio, &data);

    return std::string(data, len);
}

std::string Crypto::sha256_hex(const std::string& input)
{
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();

    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx, input.data(), input.size());

    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int len = 0;
    EVP_DigestFinal_ex(ctx, digest, &len);

    EVP_MD_CTX_free(ctx);

    return to_hex(digest, len);
}

std::pair<std::string, std::string> Crypto::generate_key_pair()
{
    EVP_PKEY* pkey = EVP_EC_gen("prime256v1");
    if (!pkey) throw std::runtime_error("key generation failed");

    BIO* private_bio = BIO_new(BIO_s_mem());
    PEM_write_bio_PrivateKey(private_bio, pkey, nullptr, nullptr, 0, nullptr, nullptr);
    std::string private_key = bio_to_string(private_bio);

    BIO* public_bio = BIO_new(BIO_s_mem());
    PEM_write_bio_PUBKEY(public_bio, pkey);
    std::string public_key = bio_to_string(public_bio);

    BIO_free(private_bio);
    BIO_free(public_bio);
    EVP_PKEY_free(pkey);

    return {private_key, public_key};
}

std::string Crypto::sign(const std::string& private_key_pem, const std::string& message)
{
    BIO* bio = BIO_new_mem_buf(private_key_pem.data(), (int) private_key_pem.size());
    EVP_PKEY* pkey = PEM_read_bio_PrivateKey(bio, nullptr, nullptr, nullptr);
    BIO_free(bio);
    if (!pkey) throw std::runtime_error("bad private key");

    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    EVP_DigestSignInit(ctx, nullptr, EVP_sha256(), nullptr, pkey);
    EVP_DigestSignUpdate(ctx, message.data(), message.size());

    size_t siglen = 0;
    EVP_DigestSignFinal(ctx, nullptr, &siglen);
    std::vector<unsigned char> sig(siglen);
    EVP_DigestSignFinal(ctx, sig.data(), &siglen);

    EVP_MD_CTX_free(ctx);
    EVP_PKEY_free(pkey);

    return to_hex(sig.data(), siglen);
}

bool Crypto::verify(const std::string& public_key_pem, const std::string& message, const std::string& hex_signature)
{
    BIO* bio = BIO_new_mem_buf(public_key_pem.data(), (int) public_key_pem.size());
    EVP_PKEY* pkey = PEM_read_bio_PUBKEY(bio, nullptr, nullptr, nullptr);
    BIO_free(bio);
    if (!pkey) return false;

    std::vector<unsigned char> sig = from_hex(hex_signature);

    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    EVP_DigestVerifyInit(ctx, nullptr, EVP_sha256(), nullptr, pkey);
    EVP_DigestVerifyUpdate(ctx, message.data(), message.size());
    int rc = EVP_DigestVerifyFinal(ctx, sig.data(), sig.size());

    EVP_MD_CTX_free(ctx);
    EVP_PKEY_free(pkey);

    return rc == 1;
}

std::string Crypto::to_hex(const unsigned char* data, size_t len)
{
    std::stringstream ss;
    for (size_t i = 0; i < len; ++i)
    {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(data[i]);
    }

    return ss.str();
}

std::vector<unsigned char> Crypto::from_hex(const std::string& hex)
{
    std::vector<unsigned char> out;
    for (unsigned int i = 0; i + 1 < hex.size(); i += 2)
    {
        out.push_back(static_cast<unsigned char>(std::stoi(hex.substr(i, 2), nullptr, 16)));
    }

    return out;
}
