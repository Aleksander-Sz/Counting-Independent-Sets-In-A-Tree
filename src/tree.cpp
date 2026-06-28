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

long long count_nodes(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    long long total = 1;
    for (Node* child : root->children) {
        total += count_nodes(child);
    }
    return total;
}
