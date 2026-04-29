#include "parser.hpp"
#include "solver.hpp"

int main() {
    Node* root = parse_tree("../examples/example_1.txt");
    uint32_t is = count_is(root);
    std::cout << is << std::endl;

    return 0;
}