#include "../include/block.h"
#include "../lib/sha256.h"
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
            data("") {}
    
    Block::Block(int _index, std::string _hash, std::string _previous_hash, std::chrono::system_clock::time_point _timestamp, std::string_view _data) {
        this->index = _index;
        this->hash = _hash;
        this->previous_hash = _previous_hash;
        this->timestamp = _timestamp;
        this->data = _data;
    }

    bool Block::operator == (const Block& other) const {
        return this->index == other.index
        && this->previous_hash == other.previous_hash
        && this->hash == other.hash
        && this->data == other.data;
    }

    BlockChain::BlockChain() {
        this->genesis_block  = Block(0,"816534932c2b7154836da6afc367695e6337db8a921823784c14378abed4f7d7", "", std::chrono::system_clock::now(), "Genesis block");
    }


    std::string calculate_hash(Block &block) {
        SHA256 sha256_hash;
        return sha256_hash(std::format("{}{}{}{}", block.index, block.previous_hash, block.timestamp, block.data));
    }

    std::string calculate_hash(Block& prev_block, int index, std::chrono::system_clock::time_point timestamp, std::string_view data) {
        SHA256 sha256_hash;
        return sha256_hash(std::format("{}{}{}{}", index, prev_block.hash, timestamp, data));
    }

    void BlockChain::generate_block(std::string block_data) {
        auto previous_block = this->get_latest_block();
        int next_index = previous_block.index + 1;
        auto time = std::chrono::system_clock::now();
        std::string hash = naivecoin::calculate_hash(previous_block, next_index, time, block_data);
        auto new_block = Block(next_index, hash, previous_block.hash, time, block_data);
        
        this->add_block(new_block);

    }

    Block& BlockChain::get_latest_block() {
        if (!this->chain.empty()) {
            return this->chain.back();
        }
        return this->genesis_block;
    }

    //FIX: verify the blocks integrity first.
    void BlockChain::add_block(Block new_block) {
        this->chain.push_back(new_block);
    }

    bool is_valid_new_block(Block &new_block, Block &previous_block) {
        if (previous_block.index + 1 != new_block.index) {
            std::println("Invalid block: {}", new_block.index);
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
    
    std::vector<Block> BlockChain::get_blocks() {
        return this->chain;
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
