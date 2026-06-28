#include "solver.hpp"

long long count_is(Node* root, std::map<long long, long long>& dp) {
    if (dp[root->id] > 0) return dp[root->id];

    long long first_total = 1, second_total = 1;
    for (auto child : root->children) {
        first_total *= count_is(child, dp);
        for (auto gchild : child->children) {
            second_total *= count_is(gchild, dp);
        }
    }
    long long result = first_total + second_total;
    dp[root->id] = result; 

    return result;
}

long long count_is(Node* root) {
    std::map<long long, long long> dp;
    return count_is(root, dp);
}