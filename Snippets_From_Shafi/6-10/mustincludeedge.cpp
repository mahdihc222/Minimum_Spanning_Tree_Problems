/* QUESTION 9: Must-Include Edge
Find the MST, but you are FORCED to include a specific edge (u, v) with weight w.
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
    int N, M;
    if (!(cin >> N >> M)) return 0;

    // Read the mandatory edge first
    int u_force, v_force, w_force;
    cin >> u_force >> v_force >> w_force;

    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    /* EXPLANATION:
    1. Initialize the DSU.
    2. IMMEDIATELY unite the mandatory edge and add its weight.
    3. Run standard Kruskal's on the rest. 
       If the mandatory edge appears again in the list, DSU will return false 
       (already connected), so it won't be added twice.
       Any edge that would form a cycle with the mandatory edge is naturally skipped.
    */

    DSU dsu(N);
    dsu.unite(u_force, v_force);
    long long totalWeight = w_force;
    int edgesCount = 1; // We started with 1 edge

    sort(edges.begin(), edges.end(), compareEdges);

    for(const auto& edge : edges) {
        // Optimization: explicitly skip the forced edge if it appears in input list
        // (Though DSU handles it safely, this prevents confusion).
        if ((edge.u == u_force && edge.v == v_force) || 
            (edge.u == v_force && edge.v == u_force)) {
            continue; 
        }

        if(dsu.unite(edge.u, edge.v)) {
            totalWeight += edge.w;
            edgesCount++;
        }
    }

    if(edgesCount == N - 1)
        cout << "Cost with mandatory edge: " << totalWeight << endl;
    else
        cout << "IMPOSSIBLE" << endl;

    return 0;
}