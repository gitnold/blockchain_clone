#include <array>
#include <cstdlib>
#include <print>
#include <string>
#include "../include/block.h"

void print_chain(naivecoin::BlockChain& chain) {
    auto _chain = chain.get_blocks();
    std::println("Genesis Block: \t\n{} \t\n{} \t\n{}\n\n", chain.genesis_block.index, chain.genesis_block.hash, chain.genesis_block.data);

    for (auto block : _chain) {
        std::println("BlockId -> {}:  \t\nHash: {} \t\nData: {} \t\nPrevHash: {} \t\nTimeStamp: {}\n\n", block.index, block.hash, block.data, block.previous_hash, block.timestamp);
    }
}

int main(void) {
    std::println("Hello from our blockchain.");

    naivecoin::BlockChain chain1;
    std::array<std::string, 4> sample_data = {"block1", "block2", "block3", "block4"};

    for (auto block_data : sample_data) {
        chain1.generate_block(block_data);
        std::println("Creating {}", block_data);
    }

    print_chain(chain1);

    return EXIT_SUCCESS;
}
