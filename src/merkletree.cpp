#include "merkletree.hpp"
#include <vector>
#include <print>
#include <span>
#include "sha256.h"

namespace naivecoin {
inline namespace v1 {
    MerkleTree::MerkleTree(std::span<const Transaction> transactions) {
        this->compute_root(transactions);
    }
    
    const Node& MerkleTree::get_root() const {
        return this->root;
    }

    std::string MerkleTree::get_root_hash() const {
        return this->root.hash;
    }

    // TODO: add transaction verification logic.
    bool MerkleTree::verify() const {
        return true;
    }

    void MerkleTree::compute_root(std::span<const Transaction> transactions) {
        this->tree_nodes.clear();
        this->txs_hashes.clear();
        this->root_index = -1;

        if (transactions.empty()) {
            this->root = Node{};
            return;
        }

        for (const auto& tx : transactions) {
            SHA256 sha;
            std::string hash_str = sha(tx.repr());
            this->txs_hashes.push_back(hash_str);

            Node leaf;
            leaf.hash = hash_str;
            this->tree_nodes.push_back(leaf);
        }

        this->build_tree();
    }

    void MerkleTree::build_tree() {
        if (this->tree_nodes.empty()) {
            this->root = Node{};
            return;
        }

        int level_start = 0;
        int level_size = static_cast<int>(this->tree_nodes.size());

        while (level_size > 1) {
            int next_level_start = static_cast<int>(this->tree_nodes.size());
            for (int i = 0; i < level_size; i += 2) {
                int left_idx = level_start + i;
                int right_idx = (i + 1 < level_size) ? (level_start + i + 1) : left_idx;

                SHA256 sha;
                std::string combined_hash = sha(this->tree_nodes[left_idx].hash + this->tree_nodes[right_idx].hash);

                Node parent_node;
                parent_node.hash = combined_hash;
                parent_node.left = left_idx;
                parent_node.right = right_idx;

                int parent_idx = static_cast<int>(this->tree_nodes.size());
                this->tree_nodes[left_idx].parent = parent_idx;
                if (right_idx != left_idx) {
                    this->tree_nodes[right_idx].parent = parent_idx;
                }

                this->tree_nodes.push_back(parent_node);
            }
            level_start = next_level_start;
            level_size = static_cast<int>(this->tree_nodes.size()) - next_level_start;
        }

        this->root_index = static_cast<int>(this->tree_nodes.size()) - 1;
        this->root = this->tree_nodes[this->root_index];
    }

    void MerkleTree::print_tree() const {
        for (size_t i = 0; i < this->tree_nodes.size(); ++i) {
            std::println("Node [{}]: hash={}, left={}, right={}, parent={}",
                         i, this->tree_nodes[i].hash, this->tree_nodes[i].left,
                         this->tree_nodes[i].right, this->tree_nodes[i].parent);
        }
    }
}}
