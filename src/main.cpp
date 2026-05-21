#include "parser.hpp"
#include "solver.hpp"
#include "tree.hpp"

#include <iostream>

// Uruchamia solver na przykladowym drzewie z pliku examples/example_1.txt.
int main() {
    constexpr const char* example_path = "examples/example_1.txt";

    Node* root = parse_tree(example_path);
    if (root == nullptr) {
        return 1;
    }

    std::cout << count_is(root) << std::endl;
    free_tree(root);
    return 0;
}
