#include "parser.hpp"

#include <iostream>
#include <map>
#include <queue>

std::vector<std::vector<long long>> read_adj_list(std::istream& in) {
    std::vector<std::vector<long long>> adj;

    long long u, v;
    while (in >> u >> v) {
        const long long max_v = (u > v) ? u : v;
        if (max_v >= static_cast<long long>(adj.size())) {
            adj.resize(max_v + 1);
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    return adj;
}

Node* build_tree(const std::vector<std::vector<long long>>& adj) {
    if (adj.empty()) {
        return nullptr;
    }

    std::map<long long, Node*> id_node_map;
    for (long long id = 0; id < adj.size(); ++id) {
        Node* node = new Node();
        node->id = id;
        id_node_map[id] = node;
    }

    std::queue<std::pair<long long, long long>> q;
    q.push({0, UINT32_MAX});

    while (!q.empty()) {
        auto [id, parent_id] = q.front();
        q.pop();
        for (long long child_id : adj[id]) {
            if (child_id == parent_id) {
                continue;
            }
            id_node_map[id]->children.push_back(id_node_map[child_id]);
            q.push({child_id, id});
        }
    }

    return id_node_map[0];
}

Node* parse_tree(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file) {
        std::cerr << "Blad: nie mozna otworzyc pliku \"" << file_path << "\".\n";
        return nullptr;
    }

    Node* root = parse_tree(file);
    if (root == nullptr) {
        std::cerr << "Blad: plik \"" << file_path
                  << "\" jest pusty lub nie zawiera krawedzi.\n";
    }
    return root;
}

Node* parse_tree(std::istream& in) {
    const std::vector<std::vector<long long>> adj = read_adj_list(in);
    if (adj.empty()) {
        return nullptr;
    }
    return build_tree(adj);
}
