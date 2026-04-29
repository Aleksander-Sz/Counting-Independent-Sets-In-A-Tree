#include "parser.hpp"

#include <map>
#include <memory>
#include <queue>
#include <vector>

std::vector<std::vector<uint32_t>> create_adj_list(
    const std::string& file_path) {
    std::ifstream file(file_path);
    std::vector<std::vector<uint32_t>> adj;

    uint32_t u, v;
    while (file >> u >> v) {
        uint32_t max_v = (u > v) ? u : v;
        if (max_v >= static_cast<uint32_t>(adj.size())) {
            adj.resize(max_v + 1);
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    file.close();
    return adj;
}

Node* parse_tree(const std::string& file_path) {
    std::vector<std::vector<uint32_t>> adj = create_adj_list(file_path);

    std::map<uint32_t, Node*> id_node_map;
    for (uint32_t id = 0; id < adj.size(); ++id) {
        Node* node = new Node();
        node->id = id;
        id_node_map[id] = node;
    }

    std::queue<std::pair<uint32_t, uint32_t>> q;
    q.push({0, UINT32_MAX});

    while (!q.empty()) {
        auto [id, parent_id] = q.front();
        q.pop();
        for (uint32_t child_id : adj[id]) {
            if (child_id == parent_id) continue;
            id_node_map[id]->children.push_back(id_node_map[child_id]);
            q.push({child_id, id});
        }
    }

    return id_node_map[0];
}