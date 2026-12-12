
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"

// Test graphs
const Graph sample = {
    {"A", "B", "C", "D"},
    {{0,1,2}, {1,2,2}, {0,2,3},
     {2,3,1}, {0,3,9}, {1,3,7}}
};

const Graph single = {
    {"A"}, {}
};

const Graph disconnected = {
    {"A", "B", "C", "D"},
    {{0,1,3}, {2,3,4}}
};

const Graph multiple = {
    {"A", "B", "C", "D"},
    {{0,1,1}, {0,2,1}, {1,3,1}, {2,3,1}}
};

const Graph indirect = {
    {"A", "B", "C"},
    {{0,1,2}, {1,2,3}, {0,2,10}}
};

// Check whether an edge exists in the graph
bool sameEdge(const Edge& edge, int u, int v) {
    return (edge.u == u && edge.v == v) ||
           (edge.u == v && edge.v == u);
}

// MST legality
void checkMSTLegality(const Graph& graph) {
    MSTResult mst = minimumSpanningTree(graph);
    REQUIRE(mst.exists);

    int n = graph.names.size();
    CHECK(mst.selectedEdges.size() == graph.names.size() - 1);

    std::vector<int> component(n);
    std::vector<std::vector<bool>> used(
        n, std::vector<bool>(n, false));

    for (int v = 0; v < n; v++)
        component[v] = v;

    long long sum = 0;

    for (const Edge& edge : mst.selectedEdges) {
        int u = edge.u, v = edge.v;

        REQUIRE(u >= 0);
        REQUIRE(u < n);
        REQUIRE(v >= 0);
        REQUIRE(v < n);

        bool found = false;

        for (const Edge& original : graph.edges)
            if (sameEdge(original, u, v) &&
                original.weight == edge.weight)
                found = true;

        CHECK(found);
        CHECK_FALSE(used[u][v]);
        used[u][v] = used[v][u] = true;

        // An edge inside one component creates a cycle
        CHECK(component[u] != component[v]);

        int oldComponent = component[v];
        int newComponent = component[u];

        for (int i = 0; i < n; i++)
            if (component[i] == oldComponent)
                component[i] = newComponent;

        sum += edge.weight;
    }

    for (int v = 0; v < n; v++)
        CHECK(component[v] == component[0]);

    CHECK(mst.totalWeight == sum);
}

// Dijkstra legality
void checkPathLegality(const Graph& graph,
                       int source, int target) {
    PathResult path = shortestPath(graph, source, target);

    REQUIRE(path.exists);
    REQUIRE_FALSE(path.vertices.empty());

    CHECK(path.vertices.front() == source);
    CHECK(path.vertices.back() == target);

    std::vector<bool> visited(graph.names.size(), false);
    long long sum = 0;

    for (int v : path.vertices) {
        REQUIRE(v >= 0);
        REQUIRE(static_cast<std::size_t>(v) < graph.names.size());
        CHECK_FALSE(visited[v]);
        visited[v] = true;
    }

    for (std::size_t i = 1; i < path.vertices.size(); i++) {
        bool found = false;

        for (const Edge& edge : graph.edges) {
            if (sameEdge(edge, path.vertices[i-1],
                         path.vertices[i])) {
                sum += edge.weight;
                found = true;
                break;
            }
        }

        CHECK(found);
    }

    CHECK(path.totalWeight == sum);
}

// Optimality checks
void checkMSTWeight(const Graph& graph, long long weight) {
    MSTResult mst = minimumSpanningTree(graph);
    REQUIRE(mst.exists);
    CHECK(mst.totalWeight == weight);
}

void checkPathWeight(const Graph& graph,
                     int source, int target, long long weight) {
    PathResult path = shortestPath(graph, source, target);
    REQUIRE(path.exists);
    CHECK(path.totalWeight == weight);
}

// Independent exhaustive checker
void enumeratePaths(const Graph& graph, int u, int target,
                    std::vector<bool>& visited,
                    long long weight, PathResult& best) {
    if (u == target) {
        if (!best.exists || weight < best.totalWeight) {
            best.exists = true;
            best.totalWeight = weight;
        }
        return;
    }

    visited[u] = true;

    for (const Edge& edge : graph.edges) {
        int v = -1;

        if (edge.u == u)
            v = edge.v;
        else if (edge.v == u)
            v = edge.u;

        if (v != -1 && !visited[v])
            enumeratePaths(graph, v, target, visited,
                           weight + edge.weight, best);
    }

    visited[u] = false;
}

PathResult exhaustiveShortestPath(const Graph& graph,
                                  int source, int target) {
    REQUIRE(graph.names.size() <= 5);

    std::vector<bool> visited(graph.names.size(), false);
    PathResult best = {false, 0, {}};

    enumeratePaths(graph, source, target, visited, 0, best);

    return best;
}

void compareWithExhaustive(const Graph& graph,
                           int source, int target) {
    PathResult expected =
        exhaustiveShortestPath(graph, source, target);

    PathResult actual =
        shortestPath(graph, source, target);

    CHECK(actual.exists == expected.exists);

    if (actual.exists && expected.exists)
        CHECK(actual.totalWeight == expected.totalWeight);
}

// Six required test cases
TEST_CASE("Sample graph optimality") {
    checkMSTWeight(sample, 5);
    checkPathWeight(sample, 0, 3, 4);
}

TEST_CASE("Single vertex graph") {
    checkMSTWeight(single, 0);
    checkPathWeight(single, 0, 0, 0);
}

TEST_CASE("Disconnected graph with no path") {
    CHECK_FALSE(minimumSpanningTree(disconnected).exists);
    CHECK_FALSE(shortestPath(disconnected, 0, 2).exists);
}

TEST_CASE("Disconnected graph with existing path") {
    CHECK_FALSE(minimumSpanningTree(disconnected).exists);
    checkPathWeight(disconnected, 0, 1, 3);
}

TEST_CASE("Multiple optimal solutions") {
    checkMSTWeight(multiple, 3);
    checkPathWeight(multiple, 0, 3, 2);
}

TEST_CASE("Indirect path shorter than direct edge") {
    checkMSTWeight(indirect, 5);
    checkPathWeight(indirect, 0, 2, 5);
}

// Separate legality tests
TEST_CASE("MST legality") {
    checkMSTLegality(sample);
    checkMSTLegality(single);
    checkMSTLegality(multiple);
    checkMSTLegality(indirect);
}

TEST_CASE("Dijkstra legality") {
    checkPathLegality(sample, 0, 3);
    checkPathLegality(single, 0, 0);
    checkPathLegality(disconnected, 0, 1);
    checkPathLegality(multiple, 0, 3);
    checkPathLegality(indirect, 0, 2);
}

// Compare all source-target pairs in small graphs
TEST_CASE("Dijkstra compared with exhaustive checker") {
    for (const Graph& graph :
         {sample, single, disconnected, multiple, indirect}) {
        int n = graph.names.size();

        for (int s = 0; s < n; s++)
            for (int t = 0; t < n; t++)
                compareWithExhaustive(graph, s, t);
    }
}
