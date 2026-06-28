#ifndef TREE
#define TREE

#include <cstdint>
#include <memory>
#include <vector>

struct Node {
    long long id;
    std::vector<Node*> children;
};

long long count_nodes(Node* root);

void free_tree(Node* root);

#endif