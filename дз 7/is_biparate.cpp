//leetcode https://leetcode.com/problems/is-graph-bipartite/description/

class Solution {
public:
    bool bfs(const vector<vector<int>> &graph, vector<int> &colors, int start_vertex) {
        std::queue<int> bfs_queue;
        bfs_queue.push(start_vertex);

        colors[start_vertex] = 1;

        while (bfs_queue.size() != 0) {
            int curr_vertex = bfs_queue.front();
            bfs_queue.pop();

            for (auto neighbour : graph[curr_vertex]) {
                if (colors[neighbour] == 0) {
                    bfs_queue.push(neighbour);
                    colors[neighbour] = -colors[curr_vertex];
                } else if (colors[neighbour] == colors[curr_vertex]) {
                    return false;
                }
            }
        }

        return true;
    }

    bool isBipartite(const vector<vector<int>>& graph) {
        int graph_sz = graph.size();

        std::vector<int> colors(graph_sz, 0);

        for (int i = 0; i < graph_sz; i++) {
            if (colors[i] == 0) {
                if (!bfs(graph, colors, i))
                    return false;
            }
        }

        return true;
    }
};
