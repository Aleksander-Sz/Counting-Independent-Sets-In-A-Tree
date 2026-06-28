#include "generator.hpp"

#include <cstdlib>
#include <iostream>
#include <optional>
#include <random>
#include <string>

namespace {

void print_usage(const char* program) {
    std::cerr << "Uzycie: " << program
              << " <rozmiar> <liczba_przykladow> [katalog_wyjsciowy] [--seed "
                 "wartosc] [--start indeks]\n"
              << "  rozmiar            - liczba wierzcholkow drzewa (N)\n"
              << "  liczba_przykladow  - ile plikow wygenerowac\n"
              << "  katalog_wyjsciowy  - domyslnie: examples\n"
              << "  --start            - numer pierwszego pliku (domyslnie: "
                 "kolejny wolny indeks)\n";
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

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }

    const auto size_opt = parse_u64(argv[1]);
    const auto count_opt = parse_u64(argv[2]);
    if (!size_opt || !count_opt || *size_opt == 0 || *count_opt == 0) {
        std::cerr << "Blad: rozmiar i liczba przykladow musza byc dodatnimi "
                     "liczbami calkowitymi.\n";
        return 1;
    }

    std::string output_dir = "examples";
    std::optional<uint64_t> seed;
    std::optional<long long> start_index;

    for (int i = 3; i < argc; ++i) {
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

        if (arg == "--start") {
            if (i + 1 >= argc) {
                std::cerr << "Blad: brak wartosci po --start.\n";
                return 1;
            }
            const auto start_opt = parse_u64(argv[++i]);
            if (!start_opt || *start_opt == 0) {
                std::cerr << "Blad: --start musi byc dodatnia liczba calkowita.\n";
                return 1;
            }
            start_index = static_cast<long long>(*start_opt);
            continue;
        }

        if (arg.rfind("--", 0) == 0) {
            std::cerr << "Blad: nieznana opcja: " << arg << '\n';
            return 1;
        }

        output_dir = arg;
    }

    std::mt19937 rng;
    if (seed) {
        rng.seed(static_cast<long long>(*seed));
    } else {
        std::random_device rd;
        rng.seed(rd());
    }

    const long long size = static_cast<long long>(*size_opt);
    const long long count = static_cast<long long>(*count_opt);
    const long long first_index =
        start_index.value_or(next_example_index(output_dir, size));

    try {
        generate_examples(size, count, output_dir, first_index, rng);
    } catch (const std::exception& e) {
        std::cerr << "Blad: " << e.what() << '\n';
        return 1;
    }

    std::cout << "Wygenerowano " << count << " przykladow drzewa o rozmiarze "
              << size << " w katalogu \"" << output_dir << "\" (example_" << size
              << "_" << first_index << ".txt"
              << (count > 1 ? " - example_" + std::to_string(size) + "_" +
                                  std::to_string(first_index + count - 1) + ".txt"
                            : "")
              << ").\n";

    return 0;
}
