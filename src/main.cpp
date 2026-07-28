#include <array>
#include <cstdlib>
#include <format>
#include <print>
#include <string>
#include "../include/block.h"
#include "transaction.h"

void print_chain(naivecoin::BlockChain& chain) {
    auto _chain = chain.get_blocks();
    std::println("Genesis Block: \t\n{} \t\n{} \t\n{}\n\n", chain.genesis_block.index, chain.genesis_block.hash, chain.genesis_block.data);

    for (auto block : _chain) {
        std::println("BlockId -> {}:  \n\tHash: {} \n\tData: {} \n\tPrevHash: {} \n\tTimeStamp: {} \n\tMerkle root : {}\n\n", block.index, block.hash, block.data, block.previous_hash, block.timestamp, block.MerkleTree_root);
        block.print_merkle_tree();
    }
}

int main(void) {
    std::println("Hello from our blockchain.");

    naivecoin::BlockChain chain1;
    std::array<std::string, 4> sample_data = {"block1", "block2", "block3", "block4"};

    
    for (auto block_data : sample_data) {
        std::println("Creating {}", block_data);

        chain1.generate_block(block_data);
        auto& latest_block = chain1.get_latest_block();
        
        //TODO: add an inner loop that generates 10 transactions for each block.
        for (int i = 0; i <= 10; i++) {
            std::println("Adding transactions to {}", block_data);
            std::string rec {std::format("Rec_{}-{}", chain1.get_size(), i)};
            std::string sender {std::format("Send_{}-{}", chain1.get_size(), i)};

            // Seed the generator once using the current time
            std::srand(std::time(nullptr));
            // Generate a number between 1 and 100 using modulo
            int random_num = (std::rand() % 100) + 1;
            
            latest_block.add_transaction(
                naivecoin::Transaction{
                    .sender=sender,
                    .recipient=rec,
                    .value=random_num
                }
            );
        }
    }

    print_chain(chain1);

    return EXIT_SUCCESS;
}
