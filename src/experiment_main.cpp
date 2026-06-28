#include "generator.hpp"
#include "parser.hpp"
#include "solver.hpp"
#include "tree.hpp"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

void print_usage(const char* program) {
    std::cerr << "Uzycie: " << program
              << " <liczba_przykladow> <rozmiar1> [rozmiar2] ... "
                 "[--seed wartosc] [--dir katalog]\n"
              << "  liczba_przykladow  - ile przykladow wygenerowac dla kazdego "
                 "rozmiaru\n"
              << "  rozmiarN          - liczba wierzcholkow drzewa\n"
              << "  --dir             - katalog eksperymentow (domyslnie: "
                 "experiments)\n";
}

std::optional<uint64_t> parse_u64(const char* text) {
    try {
        size_t consumed = 0;
        const uint64_t value = std::stoull(text, &consumed);
        if (consumed != std::string(text).size()) {
            return std::nullopt;
        }
        return value;
    } catch (...) {
        return std::nullopt;
    }
}

std::string build_experiment_name(const std::vector<long long>& sizes,
                                  long long count_per_size,
                                  const std::optional<uint64_t>& seed) {
    std::ostringstream name;
    name << "sizes";
    for (long long size : sizes) {
        name << '_' << size;
    }
    name << "_count_" << count_per_size;
    if (seed) {
        name << "_seed_" << *seed;
    }
    return name.str();
}

std::string example_path(const std::string& dir, long long size, long long index) {
    std::ostringstream path;
    path << dir << "/example_" << size << '_' << index << ".txt";
    return path.str();
}

struct SizeBenchmarkResult {
    long long size;
    long long examples;
    double avg_solver_time_ns;
    uint64_t total_solver_time_ns;
};

SizeBenchmarkResult benchmark_size(long long size, long long count,
                                   const std::string& examples_dir) {
    uint64_t total_ns = 0;

    for (long long index = 1; index <= count; ++index) {
        const std::string path = example_path(examples_dir, size, index);
        Node* root = parse_tree(path);

        const auto start = std::chrono::steady_clock::now();
        const long long result = count_is(root);
        const auto end = std::chrono::steady_clock::now();

        total_ns += static_cast<uint64_t>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - start)
                .count());

        (void)result;
        free_tree(root);
    }

    return {size,
            count,
            static_cast<double>(total_ns) / static_cast<double>(count),
            total_ns};
}

void write_results(const std::string& result_path,
                   const std::vector<long long>& sizes, long long count_per_size,
                   const std::optional<uint64_t>& seed,
                   const std::vector<SizeBenchmarkResult>& results) {
    std::ofstream out(result_path);
    if (!out) {
        throw std::runtime_error("Nie mozna utworzyc pliku wynikow: " +
                                 result_path);
    }

    out << "# experiment\n";
    out << "# examples_per_size: " << count_per_size << '\n';
    out << "# sizes:";
    for (long long size : sizes) {
        out << ' ' << size;
    }
    out << '\n';
    if (seed) {
        out << "# seed: " << *seed << '\n';
    }
    out << "# avg_solver_time: sredni czas dzialania solvera (count_is) w ns\n";
    out << "size,examples_per_size,avg_solver_time_ns,total_solver_time_ns\n";

    out << std::fixed << std::setprecision(2);
    for (const auto& row : results) {
        out << row.size << ',' << row.examples << ',' << row.avg_solver_time_ns
            << ',' << row.total_solver_time_ns << '\n';
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }

    const auto count_opt = parse_u64(argv[1]);
    if (!count_opt || *count_opt == 0) {
        std::cerr << "Blad: liczba przykladow musi byc dodatnia liczba "
                     "calkowita.\n";
        return 1;
    }

    std::vector<long long> sizes;
    std::string experiments_dir = "experiments";
    std::optional<uint64_t> seed;

    for (int i = 2; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "--seed") {
            if (i + 1 >= argc) {
                std::cerr << "Blad: brak wartosci po --seed.\n";
                return 1;
            }
            seed = parse_u64(argv[++i]);
            if (!seed) {
                std::cerr << "Blad: niepoprawna wartosc --seed.\n";
                return 1;
            }
            continue;
        }

        if (arg == "--dir") {
            if (i + 1 >= argc) {
                std::cerr << "Blad: brak wartosci po --dir.\n";
                return 1;
            }
            experiments_dir = argv[++i];
            continue;
        }

        if (arg.rfind("--", 0) == 0) {
            std::cerr << "Blad: nieznana opcja: " << arg << '\n';
            return 1;
        }

        const auto size_opt = parse_u64(arg.c_str());
        if (!size_opt || *size_opt == 0) {
            std::cerr << "Blad: niepoprawny rozmiar: " << arg << '\n';
            return 1;
        }
        sizes.push_back(static_cast<long long>(*size_opt));
    }

    if (sizes.empty()) {
        std::cerr << "Blad: podaj co najmniej jeden rozmiar drzewa.\n";
        return 1;
    }

    const long long count_per_size = static_cast<long long>(*count_opt);
    const std::string experiment_name =
        build_experiment_name(sizes, count_per_size, seed);
    const std::string examples_dir = experiments_dir + "/examples/" + experiment_name;
    const std::string result_path = experiments_dir + "/" + experiment_name + ".txt";

    std::mt19937 rng;
    if (seed) {
        rng.seed(static_cast<long long>(*seed));
    } else {
        std::random_device rd;
        rng.seed(rd());
    }

    try {
        fs::create_directories(examples_dir);
        fs::create_directories(experiments_dir);

        for (long long size : sizes) {
            generate_examples(size, count_per_size, examples_dir, 1, rng);
        }

        std::vector<SizeBenchmarkResult> results;
        results.reserve(sizes.size());

        for (long long size : sizes) {
            std::cout << "Pomiar dla rozmiaru " << size << "...\n";
            results.push_back(benchmark_size(size, count_per_size, examples_dir));
        }

        write_results(result_path, sizes, count_per_size, seed, results);
    } catch (const std::exception& e) {
        std::cerr << "Blad: " << e.what() << '\n';
        return 1;
    }

    std::cout << "Zapisano wyniki do \"" << result_path << "\".\n";
    std::cout << "Przyklady wejsciowe w \"" << examples_dir << "\".\n";

    return 0;
}
