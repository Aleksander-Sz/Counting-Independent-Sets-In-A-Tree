#include "tree.hpp"

void free_tree(Node* root) {
    if (root == nullptr) {
        return;
    }

    for (Node* child : root->children) {
        free_tree(child);
    }
    delete root;
}

uint32_t count_nodes(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    uint32_t total = 1;
    for (Node* child : root->children) {
        total += count_nodes(child);
    }
    return total;
}
