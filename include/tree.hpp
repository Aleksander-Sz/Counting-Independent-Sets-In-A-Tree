#ifndef TREE
#define TREE

#include <cstdint>
#include <memory>
#include <vector>

struct Node {
    uint32_t id;
    std::vector<Node*> children;
};

uint32_t count_nodes(Node* root);

void free_tree(Node* root);

#endif