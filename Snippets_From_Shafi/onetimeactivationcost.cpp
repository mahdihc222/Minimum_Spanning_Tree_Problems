/* PROBLEM: MST with Node Activation Costs (Kruskal's Version)
Every node has a one-time activation cost.
Solution: Use a Supernode (0). Add edges (0 -> i) with weight = ActivationCost[i].
Then run Kruskal's on all edges combined.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

struct Edge {
    int u, v, w;
};

// Comparator to sort edges by weight (smallest first)
bool compareEdges(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

class DSU {
    vector<int> parent;
public:
    // Initialize for N+1 nodes (0 to N)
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

    vector<Edge> allEdges;

    // 1. Read Activation Costs and create "Virtual Edges" from Supernode 0
    for (int i = 1; i <= N; ++i) {
        int activationCost;
        cin >> activationCost;
        // Edge between Supernode (0) and Node (i)
        allEdges.push_back({0, i, activationCost});
    }

    // 2. Read standard edges
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        allEdges.push_back({u, v, w});
    }

    // 3. Sort ALL edges (virtual and real) together
    sort(allEdges.begin(), allEdges.end(), compareEdges);

    DSU dsu(N); // DSU handles 0..N automatically
    long long totalCost = 0;
    int edgesCount = 0;

    for (const auto& edge : allEdges) {
        if (dsu.unite(edge.u, edge.v)) {
            totalCost += edge.w;
            edgesCount++;
        }
    }

    // We need to connect N+1 nodes (0 to N), so we need N edges.
    if (edgesCount == N) {
        cout << "Min Total Cost: " << totalCost << endl;
    } else {
        cout << "IMPOSSIBLE" << endl;
    }

    return 0;
}