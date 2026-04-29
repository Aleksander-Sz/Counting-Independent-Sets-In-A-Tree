#ifndef PARSER
#define PARSER

#include "tree.hpp"

#include <fstream>
#include <iostream>
#include <string>

// returns root of the tree
Node* parse_tree(const std::string& file_path);

#endif