/* QUESTION 8: Degree Constrained Root
Find a Minimum Spanning Tree where the Root node (Node 1) has a degree of exactly 1.
(i.e., The root is connected to the rest of the network by exactly one cable).
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <climits>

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
    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<Edge> edges;
    vector<Edge> rootEdges; // Separate list for edges connected to Node 1

    for(int i = 0; i < M; ++i) {
        int u, v, w; 
        cin >> u >> v >> w;
        if(u == 1 || v == 1) {//root jodi one theke hoy.
            rootEdges.push_back({u, v, w});
        } else {
            edges.push_back({u, v, w});
        }
    }

    /* EXPLANATION:
    1. To ensure Node 1 has degree 1, we must NOT use it as an intermediate 
       path between other nodes.
    2. We run Kruskal's on all nodes EXCEPT Node 1 (using edges connecting 2..N).
       This forms a connected component of N-1 nodes.
    3. Finally, we look at all edges connected to Node 1 and pick the single 
       cheapest one to attach Node 1 to that large component.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N); // Will essentially manage sets for 2, 3... N
    long long totalWeight = 0;
    int edgesCount = 0;

    // Phase 1: Connect 2...N
    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            totalWeight += edge.w;
            edgesCount++;
        }
    }

    // Check if 2...N are fully connected (should have N-2 edges)
    if(edgesCount < N - 2) {
        cout << "IMPOSSIBLE (Rest of graph disconnected)" << endl;
        return 0;
    }

    // Phase 2: Attach Node 1
    int minRootCost = INT_MAX;
    bool attached = false;
    
    for(const auto& edge : rootEdges) {
        // We just need the cheapest edge. Since 2..N are connected, 
        // any edge from 1 to {2..N} is valid.
        if(edge.w < minRootCost) {
            minRootCost = edge.w;
            attached = true;
        }
    }

    if(attached) {
        cout << "Total Cost with Degree-1 Root: " << totalWeight + minRootCost << endl;
    } else {
        cout << "IMPOSSIBLE (Root cannot reach graph)" << endl;
    }

    return 0;
}