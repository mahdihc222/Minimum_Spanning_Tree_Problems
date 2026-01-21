#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

// Each connection has a specific latency value [cite: 9]
struct Edge {
    int u, v, w;
};

class DSU {
    vector<int> parent;
    int components;
public:
    DSU(int n) {
        parent.resize(n + 1);//n+1 , that means 1 based indexing er jonno 
        for (int i = 0; i <= n; ++i) parent[i] = i;
        components = n; // Start with N individual server components [cite: 7]
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
            components--; // Decrement as servers connect 
        }
    }
    int getComponents() { return components; }
};

int main() {
    int N, M; // N servers, M potential connections [cite: 13]
    if (!(cin >> N >> M)) return 0;

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w; // Read u, v, w [cite: 14]
    }

    // Sort edges by latency to facilitate the sliding window 
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    int minDifference = INT_MAX;
    bool possible = false;

    // Iterate through each edge as a potential 'minimum latency' 
    for (int i = 0; i < M; ++i) {
        DSU dsu(N);
        
        // Try to connect all servers using edges from index i onwards 
        for (int j = i; j < M; ++j) {
            dsu.unite(edges[j].u, edges[j].v);
            
            // If the network is connected (1 component), check the difference 
            if (dsu.getComponents() == 1) {
                int currentDiff = edges[j].w - edges[i].w;
                if (currentDiff < minDifference) {
                    minDifference = currentDiff;
                }
                possible = true;
                break; // Found the smallest max for this specific min
            }
        }
    }

    // If impossible to connect all servers, print -1 [cite: 17]
    if (!possible) cout << -1 << endl;
    else cout << minDifference << endl; // Print the minimum possible difference [cite: 16]

    return 0;
}