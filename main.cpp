
#include "Algorithms.h"
#include <iostream>
#include <map>
#include <algorithm>

int main() {
    int n, m;
    std::cin >> n >> m;

    Graph graph;
    std::map<std::string, int> id;

    for (int i = 0; i < n; i++) {
        std::string name;
        std::cin >> name;

        graph.names.push_back(name);
        id[name] = i;
    }

    for (int i = 0; i < m; i++) {
        std::string u, v;
        long long weight;

        std::cin >> u >> v >> weight;

        graph.edges.push_back(
            {id[u], id[v], weight}
        );
    }

    std::string sourceName, targetName;
    std::cin >> sourceName >> targetName;

    int source = id[sourceName];
    int target = id[targetName];

    MSTResult mst = minimumSpanningTree(graph);

    PathResult path = shortestPath(graph, source, target);

    std::cout << "MST\n";

    if (!mst.exists) {
        std::cout << "NONE\n";
    } else {
        for (Edge& edge : mst.selectedEdges) {
            if (graph.names[edge.u] > graph.names[edge.v]) {
                std::swap(edge.u, edge.v);
            }
        }

        std::sort(mst.selectedEdges.begin(),
                  mst.selectedEdges.end(),
                  [&](const Edge& a, const Edge& b) {
            if (a.weight != b.weight) {
                return a.weight < b.weight;
            }

            if (graph.names[a.u] != graph.names[b.u]) {
                return graph.names[a.u] < graph.names[b.u];
            }

            return graph.names[a.v] < graph.names[b.v];
        });

        std::cout << mst.totalWeight << " "
                  << mst.selectedEdges.size() << "\n";

        for (const Edge& edge : mst.selectedEdges) {
            std::cout << graph.names[edge.u] << " "
                      << graph.names[edge.v] << " "
                      << edge.weight << "\n";
        }
    }

    std::cout << "DIJKSTRA\n";

    if (!path.exists) {
        std::cout << "NO_PATH\n";
    } else {
        std::cout << path.totalWeight << " "
                  << path.vertices.size() - 1 << "\n";

        for (std::size_t v = 0; v < path.vertices.size(); v++) {
            if (v != 0) {
                std::cout << " ";
            }

            std::cout << graph.names[path.vertices[v]];
        }

        std::cout << "\n";
    }

    return 0;

}
