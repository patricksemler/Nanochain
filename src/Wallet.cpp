#include "Crypto.h"
#include "Wallet.h"

Wallet::Wallet()
{
    auto keys = Crypto::generate_key_pair();
    _private_key = keys.first;
    _public_key = keys.second;
    _address = Crypto::sha256_hex(_public_key);
}

const std::string& Wallet::get_public_key() const
{
    return _public_key;
}

const std::string& Wallet::get_address() const
{
    return _address;
}

void Wallet::sign(Transaction& tx) const
{
    std::string sig = Crypto::sign(_private_key, tx.to_string());
    tx.set_signature(sig, _public_key);
}