#include <iostream>
#include <queue>
#include <vector>
#include <set>

bool isTree(const std::vector<std::vector<int>> &graph, int start_vertex) {
    int graph_sz = graph.size();

    std::set<int> visited;
    std::vector<int> parents_array(graph_sz, -1);

    std::queue<int> bfs_queue;
    bfs_queue.push(start_vertex);

    while (bfs_queue.size() != 0) {
        int curr_vertex = bfs_queue.front();
        bfs_queue.pop();

        visited.insert(curr_vertex);

        for (auto neighbour : graph[curr_vertex]) {
            if (visited.count(neighbour) == 0) {
                bfs_queue.push(neighbour);
                parents_array[neighbour] = curr_vertex;
            } else {
                if (parents_array[curr_vertex] != neighbour)
                    return false;
            }
        }
    }

    return (visited.size() == graph_sz);
}

int main() {
    std::cout << std::boolalpha;

    std::vector<std::vector<int>> graph = {{}};
    std::cout << isTree(graph, 0) << '\n'; // true

    graph = {{1}, {0}};
    std::cout << isTree(graph, 0) << '\n'; // true

    graph = {{1, 2}, {0, 3}, {0}, {1}};
    std::cout << isTree(graph, 0) << '\n'; // true
    std::cout << isTree(graph, 3) << '\n'; // true

    graph = {{1, 2}, {0, 2}, {0, 1}};
    std::cout << isTree(graph, 0) << '\n'; // false

    graph = {{1}, {0}, {3}, {2}};
    std::cout << isTree(graph, 0) << '\n'; // false

    graph = {{}, {2, 3}, {1, 3}, {1, 2}};
    std::cout << isTree(graph, 0) << '\n'; // false
    std::cout << isTree(graph, 1) << '\n'; // false
}
