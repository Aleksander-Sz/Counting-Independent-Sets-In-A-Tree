#ifndef PARSER
#define PARSER

#include "tree.hpp"

#include <fstream>
#include <iostream>
#include <istream>
#include <string>
#include <vector>

std::vector<std::vector<long long>> read_adj_list(std::istream& in);

// returns root of the tree, or nullptr on error
Node* build_tree(const std::vector<std::vector<long long>>& adj);

Node* parse_tree(const std::string& file_path);
Node* parse_tree(std::istream& in);

#endif
