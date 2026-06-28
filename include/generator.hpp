#ifndef GENERATOR
#define GENERATOR

#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

std::vector<std::pair<long long, long long>> random_tree(long long n,
                                                       std::mt19937& rng);

void write_tree(const std::string& path,
                const std::vector<std::pair<long long, long long>>& edges);

long long next_example_index(const std::string& output_dir, long long size);

void generate_examples(long long size, long long count, const std::string& output_dir,
                       long long start_index, std::mt19937& rng);

#endif
