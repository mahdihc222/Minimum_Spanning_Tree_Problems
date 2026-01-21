/* QUESTION 16: Limited Budget
You have a fixed budget B. You want to build connections to maximize the 
size of the largest connected component (cluster of servers).
You process edges from cheapest to most expensive (Kruskal's order).
Stop adding edges if the next one would exceed your remaining budget.
Output the size of the largest component formed.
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
    vector<int> size; // Track size of each component
public:
    DSU(int n) {
        parent.resize(n + 1);
        size.resize(n + 1, 1); // Each node starts as size 1
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    // Returns true if merged, and updates component size
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            // Union by size/rank logic (simplified)
            parent[root_i] = root_j;
            size[root_j] += size[root_i]; // Combine sizes
            return true;
        }
        return false;
    }
    int getSize(int i) {
        return size[find(i)];
    }
};

int main() {
    int N, M;
    long long Budget;
    // Input: Nodes, Edges, Total Budget
    if (!(cin >> N >> M >> Budget)) return 0;

    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    /* EXPLANATION:
    We sort edges by cost (cheapest first). 
    We add edges to the graph as long as we have budget.
    We track the size of components using the DSU.
    At the end, we scan to find the maximum component size.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    long long currentCost = 0;

    for(const auto& edge : edges) {
        // If we can afford this edge
        if(currentCost + edge.w <= Budget) {
            // Only pay if it actually connects two different components
            // (Standard Kruskal's logic: redundant edges are free or skipped? 
            // Usually skipped to save budget for useful edges).
            if(dsu.find(edge.u) != dsu.find(edge.v)) {
                dsu.unite(edge.u, edge.v);
                currentCost += edge.w;
            }
        }
    }

    int maxComponentSize = 0;
    for(int i = 1; i <= N; ++i) {
        // Find the size of the component node 'i' belongs to
        int s = dsu.getSize(i);
        if(s > maxComponentSize) {
            maxComponentSize = s;
        }
    }

    cout << "Max Component Size with Budget " << Budget << ": " << maxComponentSize << endl;

    return 0;
}