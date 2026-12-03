#include <iostream>
#include <vector>

bool dfs(const std::vector<std::vector<int>> &graph, int curr_vertex, int parent,
         std::vector<bool> visited) {
    visited[curr_vertex] = true;

    for (auto neighbour : graph[curr_vertex]) {
        if (neighbour != parent)
            if (visited[neighbour] == true || dfs(graph, neighbour, curr_vertex, visited))
                return true;
    }

    return false;
}

bool has_cycle(const std::vector<std::vector<int>> &graph) {
    int graph_sz = graph.size();
    std::vector<bool> visited(graph_sz, false);

    for (int curr_vertex = 0; curr_vertex < graph_sz; curr_vertex++) {
        if (!visited[curr_vertex] && dfs(graph, curr_vertex, -1, visited))
            return true;
    }

    return false;
}

int main() {
    std::cout << std::boolalpha;

    std::vector<std::vector<int>> graph{{}};
    std::vector<bool> visited(graph.size(), false);
    std::cout << dfs(graph, 0, -1, visited) << '\n'; // false

    graph = {{1}, {0}};
    visited.assign(graph.size(), false);
    std::cout << dfs(graph, 0, -1, visited) << '\n'; // false

    graph = {{1, 2}, {0, 3}, {0}, {1}};
    visited.assign(graph.size(), false);
    std::cout << dfs(graph, 0, -1, visited) << '\n'; // false

    graph = {{1, 2}, {0, 2}, {0, 1}};
    visited.assign(graph.size(), false);
    std::cout << dfs(graph, 0, -1, visited) << '\n'; // true

    graph = {{1}, {0}, {3}, {2}, {}};
    visited.assign(graph.size(), false);
    std::cout << dfs(graph, 0, -1, visited) << '\n'; // false
    std::cout << dfs(graph, 2, -1, visited) << '\n'; // false
    std::cout << dfs(graph, 4, -1, visited) << '\n'; // false

    graph = {{1}, {0}, {3, 4}, {2, 4}, {2, 3}};
    visited.assign(graph.size(), false);
    std::cout << dfs(graph, 0, -1, visited) << '\n'; // false
    std::cout << dfs(graph, 2, -1, visited) << '\n'; // true
}
