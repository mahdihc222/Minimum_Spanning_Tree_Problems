/* QUESTION 2: Maximum Spanning Tree
Find a spanning tree that maximizes the total weight of edges.
Often used for finding the most reliable path where weights represent bandwidth.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

struct Edge {
    int u, v, w;
};

// Comparator for Descending Order (Largest first)
bool compareEdgesDesc(const Edge& a, const Edge& b) {
    return a.w > b.w;
}

class DSU {
    vector<int> parent;
public:
    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
            return true;
        }
        return false;
    }
};

int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    /* EXPLANATION:
    This is identical to Kruskal's, but we reverse the sorting order.
    We pick the largest edges first. If an edge doesn't form a cycle,
    we take it. This greedily builds the maximum weight tree.
    */

    sort(edges.begin(), edges.end(), compareEdgesDesc);

    DSU dsu(N);
    long long totalWeight = 0;
    int edgesCount = 0;

    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            totalWeight += edge.w;
            edgesCount++;
        }
    }

    if (edgesCount == N - 1) {
        cout << "Max Spanning Tree Weight: " << totalWeight << endl;
    } else {
        cout << "IMPOSSIBLE" << endl;
    }

    return 0;
}