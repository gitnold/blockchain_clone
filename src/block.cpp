#include "block.hpp"
#include "../lib/sha256.h"
#include "block.hpp"
#include "merkletree.hpp"
#include "transaction.hpp"
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <format>
#include <print>
#include <string>
#include <string_view>
#include <vector>

//FIX: put all blockchain fucntions in a class.

namespace naivecoin {
inline namespace v1 {

    Block::Block()
        : index(0),
          hash(""),
          previous_hash(""),
          timestamp(std::chrono::system_clock::now()),
          data(""),
          MerkleTree_root(""),
          transactions(),
          tx_tree() {}
    
    Block::Block(int _index, std::string _hash, std::string _previous_hash,
                 std::chrono::system_clock::time_point _timestamp, std::string _data,
                 std::vector<Transaction> _txs)
        : index(_index),
          hash(std::move(_hash)),
          previous_hash(std::move(_previous_hash)),
          timestamp(_timestamp),
          data(std::move(_data)),
          MerkleTree_root(""),
          transactions(std::move(_txs)),
          tx_tree(transactions)
    {
        MerkleTree_root = tx_tree.get_root_hash();
    }


    bool Block::operator == (const Block& other) const {
        return this->index == other.index
        && this->previous_hash == other.previous_hash
        && this->hash == other.hash
        && this->MerkleTree_root == other.MerkleTree_root
        && this->data == other.data;
    }

    BlockChain::BlockChain() {
        this->genesis_block  = Block(0,"816534932c2b7154836da6afc367695e6337db8a921823784c14378abed4f7d7", "", std::chrono::system_clock::now(), "Genesis block");
    }

    std::string calculate_hash(const Block &block) {
        SHA256 sha256_hash;
        return sha256_hash(std::format("{}{}{}{}{}", block.index, block.previous_hash, block.timestamp, block.data, block.MerkleTree_root));
    }

    std::string calculate_hash(const Block& prev_block, int index, std::chrono::system_clock::time_point timestamp, std::string_view data, std::string_view MerkleTree_root) {
        SHA256 sha256_hash;
        return sha256_hash(std::format("{}{}{}{}{}", index, prev_block.hash, timestamp, data, MerkleTree_root));
    }

    void BlockChain::generate_block(std::string block_data) {
        auto previous_block = this->get_latest_block();
        int next_index = previous_block.index + 1;
        auto time = std::chrono::system_clock::now();
        std::string hash = naivecoin::calculate_hash(previous_block, next_index, time, block_data);
        auto new_block = Block(next_index, hash, previous_block.hash, time, block_data);
        
        auto index = this->add_block(new_block);
        this->block_map[hash] = index; // verify the insertion logic

    }

    // TODO: we will a true multinode setup with miners competing for transactions arbitrage. 
    bool BlockChain::apply_tx(Transaction transaction) {
        float tx_cost = 1;
        auto& sender = this->accounts[transaction.from.value];
        auto& receiver = this->accounts[transaction.to.value];

        if (sender.balance < transaction.value + tx_cost) {
            std::println("Reverting transaction!! Not enough NVX in your account");
            return false;
        }
        
        // deduct senders balance.
        sender.balance -= (transaction.value + tx_cost);
        sender.total_sent += transaction.value;

        // update the receivers balance.
        receiver.balance += transaction.value;
        receiver.total_rec += transaction.value;

        // rewards the miner for arbitraging the transaction.
        this->miners[transaction.miner.value].balance += tx_cost;

        // add the transaction to the latest block.
        this->get_latest_block().add_transaction(transaction);

        return true;
        
    }

    Block& BlockChain::get_latest_block() {
        if (!this->chain.empty()) {
            return this->chain.back();
        }
        return this->genesis_block;
    }

    //FIX: verify the blocks integrity first.
    int BlockChain::add_block(Block new_block) {
        if (new_block.previous_hash == this->get_latest_block().hash) {
            this->chain.push_back(new_block);
        }
        
        return this->chain.size() - 1; //??
    }

    bool is_valid_new_block(Block &new_block, Block &previous_block) {
        if (previous_block.index + 1 != new_block.index) {
            std::println("Invalid block : {}", new_block.index);
            return false;

        } else if (previous_block.hash != new_block.previous_hash) {
            std::println("Invalid hash:  Prev {} ::: New{}", previous_block.hash, new_block.previous_hash);
            return false;

        //TODO: check that timeseeding is done once btn hashes.
        } else if (calculate_hash(new_block) != new_block.hash) {
            std::println("Blocks hash inconsistent");
            return false;

        }

        return true;
    }
    
    // TODO: change to refs.
    std::vector<Block> BlockChain::get_blocks() {
        return this->chain;
    }

    void Block::print_merkle_tree() {
        this->tx_tree.print_tree();
    }

    void Block::add_transaction(Transaction tx) {
        this->transactions.push_back(tx);
        this->tx_tree.compute_root(this->transactions);
        this->MerkleTree_root = this->tx_tree.get_root_hash();
    }

    size_t BlockChain::get_size() {
        return this->chain.size();
    }

    void BlockChain::replace_chain(BlockChain new_chain) {
        if (this->is_valid_chain(new_chain) && (this->get_size() < new_chain.get_size())) {
            //FIX: remember to delete the chain object afterwards.
            this->chain = std::move(new_chain.get_blocks());
        }
    }


    bool BlockChain::is_valid_chain(BlockChain& _chain) {
        if (_chain.genesis_block != this->genesis_block) {
            std::println("Genesis blocks different");
            return false;

        }
        size_t min_size = std::min(this->get_size(), _chain.get_size());

        for (size_t i = 0; i < min_size; ++i) {
            if (!(this->chain[i] == _chain.get_blocks()[i])) {
                //std::cout << "Mismatch at block " << i << '\n';
                std::println("Mismatch at block {}", i);
                return false;
            }
        }
        return true; // all matching blocks equal up to the shorter chain
    }
}}
