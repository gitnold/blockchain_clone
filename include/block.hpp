#ifndef NAIVECOIN_BLOCK_H
#define NAIVECOIN_BLOCK_H

#include <cstddef>
#include <cstdint>
#include <ctime>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <chrono>
#include "merkletree.hpp"
#include "accounts.hpp"
#include "transaction.hpp"
//TODO: find a better way of representing timestamps.


namespace naivecoin {
inline namespace v1 {
    // TODO: add transaction limits to blocks.
    class Block {
        public:
            int index;
            std::string hash;
            std::string previous_hash;
            std::chrono::system_clock::time_point timestamp;
            std::string data;
            std::string MerkleTree_root;
            
            void print_merkle_tree();
            void add_transaction(Transaction tx);
            bool operator==(const Block& other) const;
            Block();
            Block(int _index, std::string _hash, std::string _previous_hash,
                  std::chrono::system_clock::time_point _timestamp, std::string _data,
                  std::vector<Transaction> _txs = {});
            ~Block() = default;

        private:
            std::vector<Transaction> transactions;
            MerkleTree tx_tree;
            
    };

    //try a singleton instance.
    class BlockChain {
        public:
            BlockChain();
            Block genesis_block;
            size_t get_size();
            void generate_genesis();
            Block& get_latest_block();
            void generate_block(std::string block_data);
            int add_block(Block new_block);
            bool apply_tx(Transaction transaction);
            bool is_valid_chain(BlockChain& _chain);
            void replace_chain(BlockChain new_chain);
            std::vector<Block> get_blocks();
            Block& get_block(std::string_view block_hash);
            
        private:
            std::unordered_map<std::string, Account> accounts;
            std::unordered_map<std::string, Account> miners;
            std::unordered_map<std::string, uint32_t> block_map;
            std::vector<Block> chain;
    };

    std::string calculate_hash(const Block& block);
    std::string calculate_hash(const Block& prev_block, int index, std::chrono::system_clock::time_point timestamp, std::string_view data, std::string_view merkle_root = ""); 
    bool is_valid_new_block(Block& new_block, Block& previous_block);


}}

#endif
