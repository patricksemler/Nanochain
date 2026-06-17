#include <stdexcept>
#include <vector>
#include "test_framework.h"
#include "Blockchain.h"
#include "Wallet.h"
#include "MerkleProof.h"

void test_reward_credits_miner()
{
    Blockchain bc(2, 100);
    bc.mine_pending_transactions("miner");
    CHECK(bc.get_balance("miner") == 100);
}

void test_signed_payment_accepted()
{
    Wallet w1, w2;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 50);
    w1.sign(tx);
    CHECK(bc.add_transaction(tx) == true);
}

void test_forged_payment_rejected()
{
    Wallet w1, w2;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 50);
    w2.sign(tx);
    CHECK(bc.add_transaction(tx) == false);
}

void test_unsigned_payment_rejected()
{
    Wallet w1, w2;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 50);
    CHECK(bc.add_transaction(tx) == false);
}

void test_overspend_rejected()
{
    Wallet w1, w2;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 200);
    w1.sign(tx);
    CHECK(bc.add_transaction(tx) == false);
}

void test_balances_after_payment()
{
    Wallet w1, w2, w3;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 20);
    w1.sign(tx);
    bc.add_transaction(tx);
    bc.mine_pending_transactions(w3.get_address());

    CHECK(bc.get_balance(w1.get_address()) == 80);
    CHECK(bc.get_balance(w2.get_address()) == 20);
    CHECK(bc.get_balance(w3.get_address()) == 100);
}

void test_double_spend_rejected()
{
    Wallet w1, w2;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 80);
    w1.sign(tx1);
    bc.add_transaction(tx1);

    Transaction tx2(w1.get_address(), w2.get_address(), 80);
    w1.sign(tx2);

    CHECK(bc.add_transaction(tx2) == false);
}

void test_full_spend_accepted()
{
    Wallet w1, w2;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 100);
    w1.sign(tx);

    CHECK(bc.add_transaction(tx) == true);
}

void test_split_spend_accepted()
{
    Wallet w1, w2;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 60);
    w1.sign(tx1);
    CHECK(bc.add_transaction(tx1) == true);

    Transaction tx2(w1.get_address(), w2.get_address(), 40);
    w1.sign(tx2);
    CHECK(bc.add_transaction(tx2) == true);

    Transaction tx3(w1.get_address(), w2.get_address(), 1);
    w1.sign(tx3);
    CHECK(bc.add_transaction(tx3) == false);
}

void test_spend_received_funds()
{
    Wallet w1, w2, w3, miner;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 50);
    w1.sign(tx1);
    bc.add_transaction(tx1);
    bc.mine_pending_transactions(miner.get_address());

    Transaction tx2(w2.get_address(), w3.get_address(), 20);
    w2.sign(tx2);
    CHECK(bc.add_transaction(tx2) == true);
}

void test_balance_from_multiple_senders()
{
    Wallet w1, w2, w3, miner;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());
    bc.mine_pending_transactions(w2.get_address());

    Transaction tx1(w1.get_address(), w3.get_address(), 40);
    w1.sign(tx1);
    bc.add_transaction(tx1);

    Transaction tx2(w2.get_address(), w3.get_address(), 25);
    w2.sign(tx2);
    bc.add_transaction(tx2);

    bc.mine_pending_transactions(miner.get_address());
    CHECK(bc.get_balance(w3.get_address()) == 65);
}

void test_mining_clears_mempool()
{
    Wallet w1, w2, miner;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 30);
    w1.sign(tx);
    bc.add_transaction(tx);
    bc.mine_pending_transactions(miner.get_address());
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.get_balance(w2.get_address()) == 30);
    CHECK(bc.get_balance(miner.get_address()) == 200);
}

void test_initial_empty_balance()
{
    Wallet w1;
    Blockchain bc(2, 100);

    CHECK(bc.get_balance(w1.get_address()) == 0);
}

void test_genesis_only_chain_valid()
{
    Blockchain bc(2, 100);
    CHECK(bc.is_valid() == true);
}

void test_multi_block_chain_valid()
{
    Wallet w1;
    Blockchain bc(2, 100);
    bc.mine_pending_transactions(w1.get_address());
    bc.mine_pending_transactions(w1.get_address());
    bc.mine_pending_transactions(w1.get_address());
    CHECK(bc.is_valid() == true);
}

void test_wallets_have_unique_addresses()
{
    Wallet w1, w2;
    CHECK(w1.get_address() != w2.get_address());
}

void test_coinbase_passes_signature_check()
{
    Transaction reward("network", "miner", 100);
    CHECK(reward.has_valid_signature() == true);
}

void test_negative_amount_throws()
{
    bool threw = false;
    try { Transaction tx("a", "b", -5); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == true);
}

void test_zero_amount_throws()
{
    bool threw = false;
    try { Transaction tx("a", "b", 0); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == true);
}

void test_empty_address_throws()
{
    bool threw = false;
    try { Transaction tx("", "b", 5); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == true);
}

void test_txid_format()
{
    Transaction tx("a", "b", 5);
    CHECK(tx.get_id().size() == 64);
}

void test_merkle_proof_valid()
{
    std::vector<Transaction> txs = {
        Transaction("a", "b", 1),
        Transaction("c", "d", 2),
        Transaction("e", "f", 3),
        Transaction("g", "h", 4)
    };
    Block block(1, txs);

    std::string txid = txs.at(2).get_id();
    std::vector<ProofStep> proof = block.get_proof(txid);

    CHECK(MerkleProof::verify_proof(txid, proof, block.get_merkle_root()) == true);
}

void test_merkle_proof_rejects_wrong_txid()
{
    std::vector<Transaction> txs = {
        Transaction("a", "b", 1),
        Transaction("c", "d", 2),
        Transaction("e", "f", 3),
        Transaction("g", "h", 4)
    };
    Block block(1, txs);

    std::vector<ProofStep> proof = block.get_proof(txs.at(2).get_id());

    CHECK(MerkleProof::verify_proof(txs.at(0).get_id(), proof, block.get_merkle_root()) == false);
}

void test_merkle_proof_odd_count()
{
    std::vector<Transaction> txs = {
        Transaction("a", "b", 1),
        Transaction("c", "d", 2),
        Transaction("e", "f", 3),
        Transaction("g", "h", 4),
        Transaction("i", "j", 5)
    };
    Block block(1, txs);

    std::string txid = txs.at(4).get_id();
    std::vector<ProofStep> proof = block.get_proof(txid);

    CHECK(MerkleProof::verify_proof(txid, proof, block.get_merkle_root()) == true);
}

void test_merkle_proof_single_transaction()
{
    std::vector<Transaction> txs = { Transaction("a", "b", 1) };
    Block block(1, txs);

    std::string txid = txs.at(0).get_id();
    std::vector<ProofStep> proof = block.get_proof(txid);

    CHECK(MerkleProof::verify_proof(txid, proof, block.get_merkle_root()) == true);
}

int main()
{
    test_reward_credits_miner();
    test_signed_payment_accepted();
    test_forged_payment_rejected();
    test_unsigned_payment_rejected();
    test_overspend_rejected();
    test_balances_after_payment();
    test_double_spend_rejected();
    test_full_spend_accepted();
    test_split_spend_accepted();
    test_spend_received_funds();
    test_balance_from_multiple_senders();
    test_mining_clears_mempool();
    test_initial_empty_balance();
    test_genesis_only_chain_valid();
    test_multi_block_chain_valid();
    test_wallets_have_unique_addresses();
    test_coinbase_passes_signature_check();
    test_negative_amount_throws();
    test_zero_amount_throws();
    test_empty_address_throws();
    test_txid_format();
    test_merkle_proof_valid();
    test_merkle_proof_rejects_wrong_txid();
    test_merkle_proof_odd_count();
    test_merkle_proof_single_transaction();

    return test_summary();
}