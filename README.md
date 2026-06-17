# Nanochain

A small proof-of-work blockchain written from scratch in C++17. Signed transactions, fee-priority mining, Merkle inclusion proofs, and full-chain validation, with OpenSSL for the cryptography.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Build](https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white)
![Crypto](https://img.shields.io/badge/crypto-OpenSSL-721412?logo=openssl&logoColor=white)
![Tests](https://img.shields.io/badge/tests-56-brightgreen)

## What it does

Nanochain is the core of a cryptocurrency, minus the networking. There is no P2P layer or persistence; everything runs in one process against an in-memory chain. It models the parts that make a chain a chain:

- **Wallets** hold an ECDSA P-256 key pair. An address is `sha256(public_key)`.
- **Transactions** are signed by the sender. Each carries an amount, a fee, and a nonce. A transaction is valid only if its signature matches the sender address, the sender can cover `amount + fee`, and the nonce is the next one expected from that account. Nonces give you replay and double-spend protection.
- **Mining** pulls transactions from the mempool highest-fee-first (up to 20 per block), prepends a coinbase paying the miner `subsidy + fees`, then grinds the block nonce until the hash has enough leading zero bits.
- **Difficulty** retargets every 10 blocks toward a target block time, with a floor.
- **Balances** are computed by replaying the chain. There is no UTXO set; it is an account model.
- **Merkle proofs** let you prove a transaction is in a block from just the block's Merkle root, without the other transactions.
- **Validation** (`is_valid`) walks the whole chain and checks proof-of-work, hash links, coinbase rules, nonce ordering, and that each block's coinbase equals `subsidy + fees`.

## How it fits together

```mermaid
flowchart LR
    W[Wallet] -->|sign| TX[Transaction]
    TX -->|add_transaction| MP[Mempool]
    MP -->|fee-priority, max 20| MINE[mine_pending_transactions]
    MINE -->|coinbase = subsidy + fees| B[Block]
    B -->|proof-of-work nonce grind| CHAIN[(Chain)]
    B -.->|tx ids| MR[Merkle root + proofs]
```

## Getting started

You need a C++17 compiler, CMake 3.16+, and OpenSSL (libcrypto).

```bash
# macOS
brew install cmake openssl

# Debian / Ubuntu
sudo apt install cmake libssl-dev g++
```

Build both targets:

```bash
cmake -S . -B build
cmake --build build
```

On macOS, Homebrew's OpenSSL is not on the default search path, so point CMake at it:

```bash
cmake -S . -B build -DOPENSSL_ROOT_DIR=$(brew --prefix openssl)
cmake --build build
```

Run the test suite (56 tests covering payments, fees, nonces, difficulty, and Merkle proofs):

```bash
./build/run_tests
```

There is also a `blockchain` target, but it is a scratch entry point: it builds a chain and mines the genesis block, nothing more. The real interface is the library API below, exercised in full by `tests/tests.cpp`.

## Usage

Link against the core sources (`src/*.cpp` except `main.cpp`) and include the headers in `src/`. A typical flow:

```cpp
#include "Blockchain.h"
#include "Wallet.h"

int main()
{
    Wallet alice, bob, miner;
    Blockchain chain;

    // Mine an empty block to alice so she has coins (reward is 50).
    chain.mine_pending_transactions(alice.get_address());

    // alice pays bob 30 with a fee of 2. First tx from an account uses nonce 0.
    Transaction tx(alice.get_address(), bob.get_address(), 30, 2, 0);
    alice.sign(tx);
    chain.add_transaction(tx);   // returns false if signature, balance, or nonce is bad

    // miner mines the pending tx and collects subsidy + the 2 fee.
    chain.mine_pending_transactions(miner.get_address());

    chain.get_balance(alice.get_address());   // 18  (50 - 30 - 2)
    chain.get_balance(bob.get_address());     // 30
    chain.get_balance(miner.get_address());   // 52  (50 + 2)
    chain.is_valid();                         // true
}
```

`add_transaction` returns `false` instead of throwing when a transaction is rejected, so check the result. The `Transaction` constructor does throw `std::invalid_argument` on malformed input (non-positive amount, negative fee, empty address).

## Tuning

These are compile-time constants, not config files or env vars. Change them in the source and rebuild.

| Parameter | Value | Where |
|---|---|---|
| Genesis difficulty | 20 leading zero bits | [Blockchain.cpp:10](src/Blockchain.cpp#L10) |
| Block reward | 50, halves every 10 blocks | [Blockchain.cpp:43](src/Blockchain.cpp#L43) |
| Minimum difficulty | 16 | [Blockchain.cpp:76](src/Blockchain.cpp#L76) |
| Retarget window | 10 blocks | [Blockchain.cpp:74](src/Blockchain.cpp#L74) |
| Target block time | 1 second | [Blockchain.cpp:75](src/Blockchain.cpp#L75) |
| Transactions per block | 20 (plus coinbase) | [Blockchain.cpp:100](src/Blockchain.cpp#L100) |
| Signature curve | prime256v1 (P-256) | [Crypto.cpp:38](src/Crypto.cpp#L38) |
| Hash | SHA-256 | [Crypto.cpp:20](src/Crypto.cpp#L20) |
