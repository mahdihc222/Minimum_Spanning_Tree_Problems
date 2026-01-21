/* QUESTION 15: K-Clustering (Max Spacing)
Instead of connecting everything into 1 tree, stop when there are exactly 
K connected components (clusters) left. 
Find the "Max Spacing", which is the weight of the smallest edge that 
connects two different clusters in this configuration.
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
    int components; // Track number of clusters
public:
    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
        components = n; // Start with N separate clusters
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
            components--; // Decrease cluster count
            return true;
        }
        return false;
    }
    int getComponents() {
        return components;
    }
};

int main() {
    int N, M, K;
    // Input: Nodes, Edges, Target Clusters K
    if (!(cin >> N >> M >> K)) return 0;

    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    /* EXPLANATION:
    We run Kruskal's algorithm but with an early stopping condition.
    We stop merging components as soon as the number of components drops to K.
    The "Max Spacing" is defined as the weight of the *next* valid edge 
    that *would* have caused a merge if we continued.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    
    // Phase 1: Run Kruskal's until we hit K clusters
    for(const auto& edge : edges) {
        if(dsu.getComponents() <= K) break; // Optimization
        dsu.unite(edge.u, edge.v);
    }

    // Phase 2: Find the "Spacing"
    // The spacing is the weight of the smallest edge that connects two 
    // DIFFERENT clusters in the current state.
    int spacing = -1;
    for(const auto& edge : edges) {
        int root_u = dsu.find(edge.u);
        int root_v = dsu.find(edge.v);
        
        // If this edge connects two currently separated clusters...
        if(root_u != root_v) {
            spacing = edge.w;
            break; // Since edges are sorted, the first one we find is the smallest
        }
    }

    cout << "Max Spacing with " << K << " clusters: " << spacing << endl;

    return 0;
}