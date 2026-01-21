/* QUESTION 6: MST with Already Built Roads
You have N cities. K roads are already built (cost 0). 
M potential new roads have costs. Find min cost to connect the rest.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

struct Edge {
    int u, v, w;
};

bool compareEdges(const Edge& a, const Edge& b) {
    return a.w < b.w;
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
    int N, M, K;
    // Input: Cities(N), Potential Roads(M), Existing Roads(K)
    if (!(cin >> N >> M >> K)) return 0;

    DSU dsu(N);

    // Process "Already Built" roads first. 
    // These are effectively edges with weight 0, so we unite them immediately.
    for (int i = 0; i < K; ++i) {
        int u, v;
        cin >> u >> v;
        dsu.unite(u, v);
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    /* EXPLANATION:
    1. We initialize the DSU and immediately 'unite' all pairs of cities 
       that have existing roads. This forms our initial connected components.
    2. We then run the standard Kruskal's algorithm on the potential new roads.
    3. The DSU will automatically skip any potential road that connects two 
       cities already linked (directly or indirectly) by the existing roads.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    long long additionalCost = 0;
    int edgesAdded = 0; 
    // Note: We don't rely strictly on edgesAdded == N-1 for success here 
    // because K roads might have already connected many nodes.
    // Instead, we could check component count if needed.

    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            additionalCost += edge.w;
            edgesAdded++;
        }
    }

    // Optional check: verify connectivity
    int components = 0;
    for(int i=1; i<=N; ++i) {
        if(dsu.find(i) == i) components++;
    }

    if(components == 1)
        cout << "Additional Cost: " << additionalCost << endl;
    else 
        cout << "IMPOSSIBLE" << endl;

    return 0;
}