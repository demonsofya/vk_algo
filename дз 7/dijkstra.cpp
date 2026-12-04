#include <queue>
#include <utility>
#include <vector>
#include <iostream>

int dijkstra(std::vector<std::vector<std::pair<int, int>>> graph, int start_vertex,
             int target_vertex) {
    int graph_sz = graph.size();
    std::vector<int> distances(graph_sz, 1e9);
    distances[start_vertex] = 0;

    using MinHeapType = std::pair<int, int>;
    std::priority_queue<MinHeapType, std::vector<MinHeapType>, std::greater<MinHeapType>>
        neighbours_min_heap;
    neighbours_min_heap.emplace(0, start_vertex);

    while (!neighbours_min_heap.empty()) {
        auto [curr_distance, curr_vertex] = neighbours_min_heap.top();
        neighbours_min_heap.pop();

        if (curr_vertex == target_vertex)
            return distances[target_vertex];

        if (curr_distance > distances[curr_vertex])
            continue;

        for (auto [neighbour, curr_weight] : graph[curr_vertex]) {
            int new_distance = curr_distance + curr_weight;

            if (new_distance < distances[neighbour]) {
                distances[neighbour] = new_distance;
                neighbours_min_heap.emplace(new_distance, neighbour);
            }
        }
    }

    return distances[target_vertex];
}

int main() {
    using Graph = std::vector<std::vector<std::pair<int, int>>>;

    Graph graph = {{}};
    std::cout << dijkstra(graph, 0, 0) << '\n'; // 0

    graph = {{{1, 10}, {2, 3}}, {{3, 2}}, {{1, 1}}, {}};
    std::cout << dijkstra(graph, 0, 1) << '\n'; // 4
    std::cout << dijkstra(graph, 0, 3) << '\n'; // 6

    graph = {{{1, 2}}, {}, {{0, 1}}};
    std::cout << dijkstra(graph, 0, 2) << '\n'; // 1000000000
    std::cout << dijkstra(graph, 2, 0) << '\n'; // 1

    graph = {{}, {{0, 0}, {2, 5}}, {}};
    std::cout << dijkstra(graph, 1, 0) << '\n'; // 0
    std::cout << dijkstra(graph, 1, 2) << '\n'; // 5
}
