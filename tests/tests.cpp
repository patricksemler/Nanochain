#include <cstdint>
#include <stdexcept>
#include <vector>
#include "test_framework.h"
#include "Blockchain.h"
#include "Wallet.h"
#include "Account.h"
#include "MerkleProof.h"

void test_reward_credits_miner()
{
    Blockchain bc;
    bc.mine_pending_transactions("miner");
    CHECK(bc.get_balance("miner") == 50);
}

void test_signed_payment_accepted()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 50, 0, 0);
    w1.sign(tx);
    CHECK(bc.add_transaction(tx) == true);
}

void test_forged_payment_rejected()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 50, 0, 0);
    w2.sign(tx);
    CHECK(bc.add_transaction(tx) == false);
}

void test_unsigned_payment_rejected()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 50, 0, 0);
    CHECK(bc.add_transaction(tx) == false);
}

void test_overspend_rejected()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 200, 0, 0);
    w1.sign(tx);
    CHECK(bc.add_transaction(tx) == false);
}

void test_balances_after_payment()
{
    Wallet w1, w2, w3;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 20, 0, 0);
    w1.sign(tx);
    bc.add_transaction(tx);
    bc.mine_pending_transactions(w3.get_address());

    CHECK(bc.get_balance(w1.get_address()) == 30);
    CHECK(bc.get_balance(w2.get_address()) == 20);
    CHECK(bc.get_balance(w3.get_address()) == 50);
}

void test_double_spend_rejected()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 30, 0, 0);
    w1.sign(tx1);
    bc.add_transaction(tx1);

    Transaction tx2(w1.get_address(), w2.get_address(), 30, 0, 1);
    w1.sign(tx2);

    CHECK(bc.add_transaction(tx2) == false);
}

void test_full_spend_accepted()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 50, 0, 0);
    w1.sign(tx);

    CHECK(bc.add_transaction(tx) == true);
}

void test_split_spend_accepted()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 30, 0, 0);
    w1.sign(tx1);
    CHECK(bc.add_transaction(tx1) == true);

    Transaction tx2(w1.get_address(), w2.get_address(), 20, 0, 1);
    w1.sign(tx2);
    CHECK(bc.add_transaction(tx2) == true);

    Transaction tx3(w1.get_address(), w2.get_address(), 1, 0, 2);
    w1.sign(tx3);
    CHECK(bc.add_transaction(tx3) == false);
}

void test_spend_received_funds()
{
    Wallet w1, w2, w3, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 50, 0, 0);
    w1.sign(tx1);
    bc.add_transaction(tx1);
    bc.mine_pending_transactions(miner.get_address());

    Transaction tx2(w2.get_address(), w3.get_address(), 20, 0, 0);
    w2.sign(tx2);
    CHECK(bc.add_transaction(tx2) == true);
}

void test_balance_from_multiple_senders()
{
    Wallet w1, w2, w3, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());
    bc.mine_pending_transactions(w2.get_address());

    Transaction tx1(w1.get_address(), w3.get_address(), 40, 0, 0);
    w1.sign(tx1);
    bc.add_transaction(tx1);

    Transaction tx2(w2.get_address(), w3.get_address(), 25, 0, 0);
    w2.sign(tx2);
    bc.add_transaction(tx2);

    bc.mine_pending_transactions(miner.get_address());
    CHECK(bc.get_balance(w3.get_address()) == 65);
}

void test_mining_clears_mempool()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 30, 0, 0);
    w1.sign(tx);
    bc.add_transaction(tx);
    bc.mine_pending_transactions(miner.get_address());
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.get_balance(w2.get_address()) == 30);
    CHECK(bc.get_balance(miner.get_address()) == 100);
}

void test_initial_empty_balance()
{
    Wallet w1;
    Blockchain bc;

    CHECK(bc.get_balance(w1.get_address()) == 0);
}

void test_genesis_only_chain_valid()
{
    Blockchain bc;
    CHECK(bc.is_valid() == true);
}

void test_multi_block_chain_valid()
{
    Wallet w1;
    Blockchain bc;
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

void test_coinbase_signature_valid()
{
    Transaction reward = Transaction::coinbase("miner", 100, 0);
    CHECK(reward.has_valid_signature() == true);
}

void test_coinbase_is_coinbase()
{
    Transaction reward = Transaction::coinbase("miner", 50, 0);
    CHECK(reward.is_coinbase() == true);
}

void test_transfer_is_not_coinbase()
{
    Transaction tx("a", "b", 5, 0, 0);
    CHECK(tx.is_coinbase() == false);
}

void test_coinbase_rejected_from_mempool()
{
    Blockchain bc;
    Transaction reward = Transaction::coinbase("attacker", 1000000, 0);
    CHECK(bc.add_transaction(reward) == false);
}

void test_coinbase_zero_amount_allowed()
{
    bool threw = false;
    try { Transaction::coinbase("miner", 0, 0); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == false);
}

void test_coinbase_negative_amount_throws()
{
    bool threw = false;
    try { Transaction::coinbase("miner", -5, 0); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == true);
}

void test_negative_amount_throws()
{
    bool threw = false;
    try { Transaction tx("a", "b", -5, 0, 0); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == true);
}

void test_zero_amount_throws()
{
    bool threw = false;
    try { Transaction tx("a", "b", 0, 0, 0); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == true);
}

void test_empty_address_throws()
{
    bool threw = false;
    try { Transaction tx("", "b", 5, 0, 0); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == true);
}

void test_txid_format()
{
    Transaction tx("a", "b", 5, 0, 0);
    CHECK(tx.get_id().size() == 64);
}

void test_nonce_out_of_order_rejected()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 10, 0, 1);
    w1.sign(tx);
    CHECK(bc.add_transaction(tx) == false);
}

void test_replay_rejected()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 10, 0, 0);
    w1.sign(tx);
    CHECK(bc.add_transaction(tx) == true);
    CHECK(bc.add_transaction(tx) == false);
}

void test_nonce_increments_after_mining()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 10, 0, 0);
    w1.sign(tx1);
    CHECK(bc.add_transaction(tx1) == true);
    bc.mine_pending_transactions(miner.get_address());

    Transaction tx2(w1.get_address(), w2.get_address(), 10, 0, 0);
    w1.sign(tx2);
    CHECK(bc.add_transaction(tx2) == false);

    Transaction tx3(w1.get_address(), w2.get_address(), 10, 0, 1);
    w1.sign(tx3);
    CHECK(bc.add_transaction(tx3) == true);
}

void test_subsidy_halving()
{
    Wallet miner;
    Blockchain bc;

    for (int i = 0; i < 10; ++i)
    {
        bc.mine_pending_transactions(miner.get_address());
    }

    CHECK(bc.get_balance(miner.get_address()) == 475);
    CHECK(bc.is_valid() == true);
}

void test_chain_valid_with_transactions()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 20, 0, 0);
    w1.sign(tx);
    bc.add_transaction(tx);
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.is_valid() == true);
}

void test_fee_paid_to_miner()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 20, 5, 0);
    w1.sign(tx);
    bc.add_transaction(tx);
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.get_balance(w1.get_address()) == 25);
    CHECK(bc.get_balance(w2.get_address()) == 20);
    CHECK(bc.get_balance(miner.get_address()) == 55);
}

void test_insufficient_balance_for_fee()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 50, 5, 0);
    w1.sign(tx);
    CHECK(bc.add_transaction(tx) == false);
}

void test_negative_fee_throws()
{
    bool threw = false;
    try { Transaction tx("a", "b", 10, -1, 0); }
    catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw == true);
}

void test_chain_valid_with_fees()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 20, 5, 0);
    w1.sign(tx);
    bc.add_transaction(tx);
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.is_valid() == true);
}

void test_supply_conserved_with_fees()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx(w1.get_address(), w2.get_address(), 20, 5, 0);
    w1.sign(tx);
    bc.add_transaction(tx);
    bc.mine_pending_transactions(miner.get_address());

    int64_t total = bc.get_balance(w1.get_address())
                  + bc.get_balance(w2.get_address())
                  + bc.get_balance(miner.get_address());
    CHECK(total == 100);
}

void test_multiple_fees_collected()
{
    Wallet w1, w2, w3, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());
    bc.mine_pending_transactions(w2.get_address());

    Transaction tx1(w1.get_address(), w3.get_address(), 10, 3, 0);
    w1.sign(tx1);
    bc.add_transaction(tx1);

    Transaction tx2(w2.get_address(), w3.get_address(), 10, 4, 0);
    w2.sign(tx2);
    bc.add_transaction(tx2);

    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.get_balance(miner.get_address()) == 57);
    CHECK(bc.get_balance(w3.get_address()) == 20);
}

void test_multiple_txs_per_sender_mined()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 5, 1, 0);
    w1.sign(tx1);
    bc.add_transaction(tx1);

    Transaction tx2(w1.get_address(), w2.get_address(), 5, 2, 1);
    w1.sign(tx2);
    bc.add_transaction(tx2);

    Transaction tx3(w1.get_address(), w2.get_address(), 5, 1, 2);
    w1.sign(tx3);
    bc.add_transaction(tx3);

    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.get_balance(w1.get_address()) == 31);
    CHECK(bc.get_balance(w2.get_address()) == 15);
    CHECK(bc.get_balance(miner.get_address()) == 54);
}

void test_chain_valid_multi_sender_fees()
{
    Wallet w1, w2, w3, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());
    bc.mine_pending_transactions(w2.get_address());

    Transaction tx1(w1.get_address(), w3.get_address(), 10, 2, 0);
    w1.sign(tx1);
    bc.add_transaction(tx1);

    Transaction tx2(w2.get_address(), w3.get_address(), 10, 3, 0);
    w2.sign(tx2);
    bc.add_transaction(tx2);

    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.is_valid() == true);
}

void test_next_nonce_counts_pending()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Transaction tx1(w1.get_address(), w2.get_address(), 5, 0, 0);
    w1.sign(tx1);
    bc.add_transaction(tx1);

    Transaction tx2(w1.get_address(), w2.get_address(), 5, 0, 1);
    w1.sign(tx2);
    bc.add_transaction(tx2);

    CHECK(bc.get_next_nonce(w1.get_address()) == 2);

    bc.mine_pending_transactions(miner.get_address());
    CHECK(bc.get_next_nonce(w1.get_address()) == 2);
}

void test_next_nonce_zero_for_unused()
{
    Wallet w1;
    Blockchain bc;
    CHECK(bc.get_next_nonce(w1.get_address()) == 0);
}

void test_block_cap_limits_transactions()
{
    Wallet w, r, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w.get_address());

    for (int i = 0; i < 25; ++i)
    {
        Transaction tx(w.get_address(), r.get_address(), 1, 0, i);
        w.sign(tx);
        bc.add_transaction(tx);
    }

    bc.mine_pending_transactions(miner.get_address());
    CHECK(bc.get_balance(r.get_address()) == 20);
    CHECK(bc.get_next_nonce(w.get_address()) == 25);

    bc.mine_pending_transactions(miner.get_address());
    CHECK(bc.get_balance(r.get_address()) == 25);
    CHECK(bc.get_next_nonce(w.get_address()) == 25);
}

void test_higher_fee_selected_under_cap()
{
    Wallet a, b, ra, rb, miner;
    Blockchain bc;
    bc.mine_pending_transactions(a.get_address());
    bc.mine_pending_transactions(b.get_address());

    for (int i = 0; i < 20; ++i)
    {
        Transaction tx(a.get_address(), ra.get_address(), 1, 1, i);
        a.sign(tx);
        bc.add_transaction(tx);
    }

    Transaction btx(b.get_address(), rb.get_address(), 1, 5, 0);
    b.sign(btx);
    bc.add_transaction(btx);

    bc.mine_pending_transactions(miner.get_address());
    CHECK(bc.get_balance(rb.get_address()) == 1);
    CHECK(bc.get_balance(ra.get_address()) == 19);

    bc.mine_pending_transactions(miner.get_address());
    CHECK(bc.get_balance(ra.get_address()) == 20);
}

void test_independent_sender_nonces()
{
    Wallet a, b, r;
    Blockchain bc;
    bc.mine_pending_transactions(a.get_address());
    bc.mine_pending_transactions(b.get_address());

    Transaction ta(a.get_address(), r.get_address(), 5, 0, 0);
    a.sign(ta);
    CHECK(bc.add_transaction(ta) == true);

    Transaction tb(b.get_address(), r.get_address(), 5, 0, 0);
    b.sign(tb);
    CHECK(bc.add_transaction(tb) == true);

    CHECK(bc.get_next_nonce(a.get_address()) == 1);
    CHECK(bc.get_next_nonce(b.get_address()) == 1);
}

void test_fee_zero_and_nonzero_mix()
{
    Wallet a, b, r, miner;
    Blockchain bc;
    bc.mine_pending_transactions(a.get_address());
    bc.mine_pending_transactions(b.get_address());

    Transaction ta(a.get_address(), r.get_address(), 5, 0, 0);
    a.sign(ta);
    bc.add_transaction(ta);

    Transaction tb(b.get_address(), r.get_address(), 5, 7, 0);
    b.sign(tb);
    bc.add_transaction(tb);

    bc.mine_pending_transactions(miner.get_address());
    CHECK(bc.get_balance(miner.get_address()) == 57);
    CHECK(bc.get_balance(r.get_address()) == 10);
}

void test_replay_after_mining_rejected()
{
    Wallet a, b, miner;
    Blockchain bc;
    bc.mine_pending_transactions(a.get_address());

    Transaction tx(a.get_address(), b.get_address(), 5, 0, 0);
    a.sign(tx);
    CHECK(bc.add_transaction(tx) == true);
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.add_transaction(tx) == false);
}

void test_retarget_raises_when_fast()
{
    CHECK(Blockchain::retarget(50, 100, 20, 16) == 21);
}

void test_retarget_lowers_when_slow()
{
    CHECK(Blockchain::retarget(200, 100, 20, 16) == 19);
}

void test_retarget_holds_on_target()
{
    CHECK(Blockchain::retarget(100, 100, 20, 16) == 20);
}

void test_retarget_respects_floor()
{
    CHECK(Blockchain::retarget(200, 100, 16, 16) == 16);
}

void test_retarget_raises_from_floor()
{
    CHECK(Blockchain::retarget(50, 100, 16, 16) == 17);
}

void test_mining_past_warmup_stays_valid()
{
    Wallet miner;
    Blockchain bc;
    for (int i = 0; i < 11; ++i)
    {
        bc.mine_pending_transactions(miner.get_address());
    }
    CHECK(bc.is_valid() == true);
    CHECK(bc.get_balance(miner.get_address()) == 500);
}

void test_account_send_creates_transaction()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Account a1(w1, bc);
    a1.send(w2.get_address(), 20, 0);
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.get_balance(w1.get_address()) == 30);
    CHECK(bc.get_balance(w2.get_address()) == 20);
}

void test_account_auto_increments_nonce()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Account a1(w1, bc);
    a1.send(w2.get_address(), 10, 0);
    a1.send(w2.get_address(), 10, 0);
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.get_balance(w2.get_address()) == 20);
    CHECK(bc.get_next_nonce(w1.get_address()) == 2);
}

void test_account_send_with_fee()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Account a1(w1, bc);
    a1.send(w2.get_address(), 20, 5);
    bc.mine_pending_transactions(miner.get_address());

    CHECK(bc.get_balance(w1.get_address()) == 25);
    CHECK(bc.get_balance(w2.get_address()) == 20);
    CHECK(bc.get_balance(miner.get_address()) == 55);
}

void test_account_returns_signed_transaction()
{
    Wallet w1, w2;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Account a1(w1, bc);
    Transaction tx = a1.send(w2.get_address(), 10, 0);

    CHECK(tx.has_valid_signature() == true);
    CHECK(tx.get_nonce() == 0);
}

void test_account_get_balance()
{
    Wallet w1, w2, miner;
    Blockchain bc;
    bc.mine_pending_transactions(w1.get_address());

    Account a1(w1, bc);
    CHECK(a1.get_balance() == 50);

    a1.send(w2.get_address(), 20, 0);
    bc.mine_pending_transactions(miner.get_address());

    CHECK(a1.get_balance() == 30);
}

void test_merkle_proof_valid()
{
    std::vector<Transaction> txs = {
        Transaction("a", "b", 1, 0, 0),
        Transaction("c", "d", 2, 0, 0),
        Transaction("e", "f", 3, 0, 0),
        Transaction("g", "h", 4, 0, 0)
    };
    Block block(1, "", txs, 1);

    std::string txid = txs.at(2).get_id();
    std::vector<ProofStep> proof = block.get_proof(txid);

    CHECK(MerkleProof::verify_proof(txid, proof, block.get_merkle_root()) == true);
}

void test_merkle_proof_rejects_wrong_txid()
{
    std::vector<Transaction> txs = {
        Transaction("a", "b", 1, 0, 0),
        Transaction("c", "d", 2, 0, 0),
        Transaction("e", "f", 3, 0, 0),
        Transaction("g", "h", 4, 0, 0)
    };
    Block block(1, "", txs, 1);

    std::vector<ProofStep> proof = block.get_proof(txs.at(2).get_id());

    CHECK(MerkleProof::verify_proof(txs.at(0).get_id(), proof, block.get_merkle_root()) == false);
}

void test_merkle_proof_odd_count()
{
    std::vector<Transaction> txs = {
        Transaction("a", "b", 1, 0, 0),
        Transaction("c", "d", 2, 0, 0),
        Transaction("e", "f", 3, 0, 0),
        Transaction("g", "h", 4, 0, 0),
        Transaction("i", "j", 5, 0, 0)
    };
    Block block(1, "", txs, 1);

    std::string txid = txs.at(4).get_id();
    std::vector<ProofStep> proof = block.get_proof(txid);

    CHECK(MerkleProof::verify_proof(txid, proof, block.get_merkle_root()) == true);
}

void test_merkle_proof_single_transaction()
{
    std::vector<Transaction> txs = { Transaction("a", "b", 1, 0, 0) };
    Block block(1, "", txs, 1);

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

    test_coinbase_signature_valid();
    test_coinbase_is_coinbase();
    test_transfer_is_not_coinbase();
    test_coinbase_rejected_from_mempool();
    test_coinbase_zero_amount_allowed();
    test_coinbase_negative_amount_throws();

    test_negative_amount_throws();
    test_zero_amount_throws();
    test_empty_address_throws();
    test_txid_format();

    test_nonce_out_of_order_rejected();
    test_replay_rejected();
    test_nonce_increments_after_mining();

    test_subsidy_halving();
    test_chain_valid_with_transactions();

    test_fee_paid_to_miner();
    test_insufficient_balance_for_fee();
    test_negative_fee_throws();
    test_chain_valid_with_fees();
    test_supply_conserved_with_fees();
    test_multiple_fees_collected();
    test_multiple_txs_per_sender_mined();
    test_chain_valid_multi_sender_fees();
    test_next_nonce_counts_pending();
    test_next_nonce_zero_for_unused();
    test_block_cap_limits_transactions();
    test_higher_fee_selected_under_cap();
    test_independent_sender_nonces();
    test_fee_zero_and_nonzero_mix();
    test_replay_after_mining_rejected();

    test_retarget_raises_when_fast();
    test_retarget_lowers_when_slow();
    test_retarget_holds_on_target();
    test_retarget_respects_floor();
    test_retarget_raises_from_floor();
    test_mining_past_warmup_stays_valid();

    test_account_send_creates_transaction();
    test_account_auto_increments_nonce();
    test_account_send_with_fee();
    test_account_returns_signed_transaction();
    test_account_get_balance();

    test_merkle_proof_valid();
    test_merkle_proof_rejects_wrong_txid();
    test_merkle_proof_odd_count();
    test_merkle_proof_single_transaction();

    return test_summary();
}
