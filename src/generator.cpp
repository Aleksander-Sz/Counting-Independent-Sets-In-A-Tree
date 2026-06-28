#include "generator.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

std::vector<std::pair<long long, long long>> random_tree(long long n,
                                                       std::mt19937& rng) {
    std::vector<std::pair<long long, long long>> edges;
    if (n <= 1) {
        return edges;
    }

    edges.reserve(n - 1);
    for (long long i = 1; i < n; ++i) {
        std::uniform_int_distribution<long long> dist(0, i - 1);
        const long long parent = dist(rng);
        edges.emplace_back(parent, i);
    }

    std::shuffle(edges.begin(), edges.end(), rng);
    return edges;
}

void write_tree(const std::string& path,
                const std::vector<std::pair<long long, long long>>& edges) {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("Nie mozna utworzyc pliku: " + path);
    }

    for (const auto& [u, v] : edges) {
        out << u << ' ' << v << '\n';
    }
}

long long next_example_index(const std::string& output_dir, long long size) {
    if (!fs::exists(output_dir)) {
        return 1;
    }

    static const std::regex pattern(R"(example_(\d+)_(\d+)\.txt)");
    long long max_index = 0;

    for (const auto& entry : fs::directory_iterator(output_dir)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        std::smatch match;
        const std::string filename = entry.path().filename().string();
        if (std::regex_match(filename, match, pattern)) {
            const long long file_size =
                static_cast<long long>(std::stoul(match[1].str()));
            if (file_size != size) {
                continue;
            }
            const long long index =
                static_cast<long long>(std::stoul(match[2].str()));
            max_index = std::max(max_index, index);
        }
    }

    return max_index + 1;
}

void generate_examples(long long size, long long count, const std::string& output_dir,
                       long long start_index, std::mt19937& rng) {
    fs::create_directories(output_dir);

    for (long long i = 0; i < count; ++i) {
        const long long index = start_index + i;
        std::ostringstream path;
        path << output_dir << "/example_" << size << "_" << index << ".txt";

        const auto edges = random_tree(size, rng);
        write_tree(path.str(), edges);
    }
}
