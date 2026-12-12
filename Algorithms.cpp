
#include "Algorithms.h"
#include <queue>
#include <limits>
#include <functional>
#include <utility>
#include <algorithm>

MSTResult minimumSpanningTree(const Graph& graph) {
    int n = graph.names.size();

    std::vector<std::vector<std::pair<int, long long>>> Adj(n);

    for (const Edge& edge : graph.edges) {
        Adj[edge.u].push_back({edge.v, edge.weight});
        Adj[edge.v].push_back({edge.u, edge.weight});
    }

    const long long INF = std::numeric_limits<long long>::max();

    std::vector<long long> key(n, INF);
    std::vector<int> pi(n, -1);
    std::vector<bool> inQ(n, true);

    std::priority_queue<
        std::pair<long long, int>,
        std::vector<std::pair<long long, int>>,
        std::greater<std::pair<long long, int>>
    > Q;

    int s = 0;
    key[s] = 0;
    pi[s] = -1;

    Q.push({key[s], s});

    while (!Q.empty()) {
        long long currentKey = Q.top().first;
        int u = Q.top().second;
        Q.pop();

        if (!inQ[u] || currentKey != key[u]) {
            continue;
        }

        inQ[u] = false;

        for (const auto& edge : Adj[u]) {
            int v = edge.first;
            long long w = edge.second;

            if (inQ[v] && (w < key[v] || pi[v] == -1)) {
                pi[v] = u;
                key[v] = w;

                Q.push({key[v], v});
            }
        }
    }

    MSTResult result;
    result.exists = true;
    result.totalWeight = 0;

    for (int v = 0; v < n; v++) {
        if (inQ[v]) {
            return {false, 0, {}};
        }

        if (pi[v] != -1) {
            result.selectedEdges.push_back(
                {pi[v], v, key[v]}
            );

            result.totalWeight += key[v];
        }
    }

    return result;

}


PathResult shortestPath(const Graph& graph,
                        int source, int target) {
    int n = graph.names.size();

    std::vector<std::vector<std::pair<int, long long>>> Adj(n);

    for (const Edge& edge : graph.edges) {
        Adj[edge.u].push_back({edge.v, edge.weight});
        Adj[edge.v].push_back({edge.u, edge.weight});
    }

    const long long INF = std::numeric_limits<long long>::max();

    std::vector<long long> d(n, INF);
    std::vector<int> pi(n, -1);
    std::vector<bool> S(n, false);

    std::priority_queue<
        std::pair<long long, int>,
        std::vector<std::pair<long long, int>>,
        std::greater<std::pair<long long, int>>
    > Q;

    int s = source;
    d[s] = 0;

    Q.push({d[s], s});

    while (!Q.empty()) {
        long long currentDistance = Q.top().first;
        int u = Q.top().second;
        Q.pop();

        if (S[u] || currentDistance != d[u]) {
            continue;
        }

        S[u] = true;

        for (const auto& edge : Adj[u]) {
            int v = edge.first;
            long long w = edge.second;

            if (S[v]) {
                continue;
            }

            if (d[u] > INF - w) {
                continue;
            }

            if (d[v] > d[u] + w || pi[v] == -1) {
                d[v] = d[u] + w;
                pi[v] = u;

                Q.push({d[v], v});
            }
        }
    }

    if (!S[target]) {
        return {false, 0, {}};
    }

    PathResult result;
    result.exists = true;
    result.totalWeight = d[target];

    for (int v = target; v != -1; v = pi[v]) {
        result.vertices.push_back(v);
    }

    std::reverse(result.vertices.begin(),
                 result.vertices.end());

    return result;

}
