#ifndef GENERATOR
#define GENERATOR

#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

std::vector<std::pair<uint32_t, uint32_t>> random_tree(uint32_t n,
                                                       std::mt19937& rng);

void write_tree(const std::string& path,
                const std::vector<std::pair<uint32_t, uint32_t>>& edges);

uint32_t next_example_index(const std::string& output_dir, uint32_t size);

void generate_examples(uint32_t size, uint32_t count, const std::string& output_dir,
                       uint32_t start_index, std::mt19937& rng);

#endif
