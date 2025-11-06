#ifndef NAIVECOIN_BLOCK_H
#define NAIVECOIN_BLOCK_H

#include <cstddef>
#include <ctime>
#include <string>
#include <string_view>
#include <vector>
#include <chrono>

//TODO: find a better way of representing timestamps.

namespace naivecoin {
inline namespace v1 {
    class Block {
        public:
            int index;
            std::string hash;
            std::string previous_hash;
            std::chrono::system_clock::time_point timestamp;
            std::string_view data;
            //class specific functions.
            bool operator==(const Block& other) const;
            Block();
            Block(int _index, std::string _hash, std::string _previous_hash, std::chrono::system_clock::time_point _timestamp, std::string_view _data);
            ~Block() = default;
    };

    //try a singleton instance.
    struct BlockChain {
        public:
            BlockChain();
            Block genesis_block;
            size_t get_size();
            void generate_genesis();
            Block& get_latest_block();
            void generate_block(std::string block_data);
            void add_block(Block new_block);
            bool is_valid_chain(BlockChain& _chain);
            void replace_chain(BlockChain new_chain);
            std::vector<Block> get_blocks();
        private:
            std::vector<Block> chain;
    };

    std::string calculate_hash(Block& prev_block, int index, std::chrono::system_clock::time_point timestamp, std::string_view data); 
    bool is_valid_new_block(Block& new_block, Block& previous_block);
    //bool is_valid_block_structure(Block& block); //no need for this as types are static and code is the same.


}}

#endif
