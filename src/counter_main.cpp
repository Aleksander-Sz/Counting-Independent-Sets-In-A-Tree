#include "parser.hpp"
#include "solver.hpp"
#include "tree.hpp"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {

void print_usage(const char* program) {
    std::cerr << "Uzycie:\n"
              << "  " << program << "                    - wprowadzanie grafu z "
                 "klawiatury\n"
              << "  " << program
              << " <plik_wejsciowy>           - wczytanie krawedzi z pliku\n"
              << "  " << program
              << " <plik_wejsciowy> -o <plik_wyjsciowy>  - zapis wyniku do "
                 "pliku\n"
              << "\n"
              << "Format wejscia: kazda linia to para wierzcholkow \"u v\" "
                 "(od 0 do N-1).\n"
              << "W trybie interaktywnym zakoncz wprowadzanie pusta linia.\n";
}

bool write_result(const std::string& path, uint32_t result) {
    std::ofstream out(path);
    if (!out) {
        std::cerr << "Blad: nie mozna zapisac wyniku do pliku \"" << path
                  << "\".\n";
        return false;
    }
    out << result << '\n';
    return true;
}

Node* read_tree_interactive() {
    std::cout << "Wprowadz krawedzie drzewa (u v), jedna krawedz na linie.\n"
              << "Zakoncz pusta linia:\n";

    std::string line;
    bool has_edges = false;
    std::ostringstream input;

    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }

        uint32_t u = 0;
        uint32_t v = 0;
        if (sscanf(line.c_str(), "%u %u", &u, &v) != 2) {
            std::cerr << "Blad: niepoprawna linia: \"" << line << "\"\n";
            return nullptr;
        }

        input << u << ' ' << v << '\n';
        has_edges = true;
    }

    if (!has_edges) {
        std::cerr << "Blad: nie wprowadzono zadnej krawedzi.\n";
        return nullptr;
    }

    std::istringstream stream(input.str());
    return parse_tree(stream);
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string input_path;
    std::string output_path;

    if (argc == 1) {
        Node* root = read_tree_interactive();
        if (root == nullptr) {
            return 1;
        }

        const uint32_t result = count_is(root);
        std::cout << result << std::endl;
        free_tree(root);
        return 0;
    }

    if (argc == 2) {
        input_path = argv[1];
    } else if (argc == 4 && std::string(argv[2]) == "-o") {
        input_path = argv[1];
        output_path = argv[3];
    } else {
        print_usage(argv[0]);
        return 1;
    }

    Node* root = parse_tree(input_path);
    if (root == nullptr) {
        return 1;
    }

    const uint32_t result = count_is(root);
    free_tree(root);

    if (output_path.empty()) {
        std::cout << result << std::endl;
        return 0;
    }

    return write_result(output_path, result) ? 0 : 1;
}
