#include "Wallet.h"

#include "Crypto.h"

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
    std::string signature = Crypto::sign(_private_key, tx.to_string());
    tx.set_signature(signature, _public_key);
}
