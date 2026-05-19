#include "generator.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

std::vector<std::pair<uint32_t, uint32_t>> random_tree(uint32_t n,
                                                       std::mt19937& rng) {
    std::vector<std::pair<uint32_t, uint32_t>> edges;
    if (n <= 1) {
        return edges;
    }

    edges.reserve(n - 1);
    for (uint32_t i = 1; i < n; ++i) {
        std::uniform_int_distribution<uint32_t> dist(0, i - 1);
        const uint32_t parent = dist(rng);
        edges.emplace_back(parent, i);
    }

    std::shuffle(edges.begin(), edges.end(), rng);
    return edges;
}

void write_tree(const std::string& path,
                const std::vector<std::pair<uint32_t, uint32_t>>& edges) {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("Nie mozna utworzyc pliku: " + path);
    }

    for (const auto& [u, v] : edges) {
        out << u << ' ' << v << '\n';
    }
}

uint32_t next_example_index(const std::string& output_dir, uint32_t size) {
    if (!fs::exists(output_dir)) {
        return 1;
    }

    static const std::regex pattern(R"(example_(\d+)_(\d+)\.txt)");
    uint32_t max_index = 0;

    for (const auto& entry : fs::directory_iterator(output_dir)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        std::smatch match;
        const std::string filename = entry.path().filename().string();
        if (std::regex_match(filename, match, pattern)) {
            const uint32_t file_size =
                static_cast<uint32_t>(std::stoul(match[1].str()));
            if (file_size != size) {
                continue;
            }
            const uint32_t index =
                static_cast<uint32_t>(std::stoul(match[2].str()));
            max_index = std::max(max_index, index);
        }
    }

    return max_index + 1;
}

void generate_examples(uint32_t size, uint32_t count, const std::string& output_dir,
                       uint32_t start_index, std::mt19937& rng) {
    fs::create_directories(output_dir);

    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t index = start_index + i;
        std::ostringstream path;
        path << output_dir << "/example_" << size << "_" << index << ".txt";

        const auto edges = random_tree(size, rng);
        write_tree(path.str(), edges);
    }
}
