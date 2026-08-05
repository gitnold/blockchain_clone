#ifndef NAIVE_MERKLE_TREE
#define NAIVE_MERKLE_TREE

#include <vector>
#include <string>
#include "transaction.hpp"

namespace naivecoin{
inline namespace v1 {
    
    // Node pointer simplifies sibling node retrieval as we can access them via the parent.
    struct Node {
        std::string hash;
        int left = -1;
        int right = -1;
        int parent = -1;
    };

    class MerkleTree {
        public:
            MerkleTree() = default;
            explicit MerkleTree(std::span<const Transaction> transactions);
            
            bool verify() const;
            const Node& get_root() const;
            std::string get_root_hash() const;
            void compute_root(std::span<const Transaction> transactions);
            void print_tree() const;
            
            ~MerkleTree() = default;
            MerkleTree(const MerkleTree&) = default;
            MerkleTree& operator=(const MerkleTree&) = default;
            MerkleTree(MerkleTree&&) noexcept = default;
            MerkleTree& operator=(MerkleTree&&) noexcept = default;

        private:
            std::vector<std::string> txs_hashes;
            Node root;
            std::vector<Node> tree_nodes;
            int root_index = -1;
            void build_tree();
    };

}
}

#endif
