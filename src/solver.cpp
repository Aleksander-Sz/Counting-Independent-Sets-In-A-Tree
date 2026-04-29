#include "solver.hpp"

uint32_t count_is(Node* root, std::map<uint32_t, uint32_t>& dp) {
    if (dp[root->id] > 0) return dp[root->id];

    uint32_t first_total = 1, second_total = 1;
    for (auto child : root->children) {
        first_total *= count_is(child, dp);
        for (auto gchild : child->children) {
            second_total *= count_is(gchild, dp);
        }
    }
    uint32_t result = first_total + second_total;
    dp[root->id] = result; 

    return result;
}

uint32_t count_is(Node* root) {
    std::map<uint32_t, uint32_t> dp;
    return count_is(root, dp);
}