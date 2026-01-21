/* QUESTION 1: The Bottleneck MST
Find a spanning tree such that the weight of the maximum edge used in the tree 
is minimized. Print this "Min-Max" weight.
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
        iota(parent.begin(), parent.end(), 0);//It is a standard library function used to fill a specified range of elements (like an array or vector) 
        //with sequentially increasing values, starting from a given initial value. 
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
    Standard Kruskal's Algorithm naturally solves the Bottleneck MST problem.
    By sorting edges from smallest to largest, the algorithm ensures that we 
    prioritize smaller edges. The moment the graph becomes fully connected, 
    the last edge added (which is the largest in the tree) is the optimal bottleneck.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    int maxEdgeWeight = 0;
    int edgesCount = 0;

    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            maxEdgeWeight = edge.w; // Update with the latest (largest so far) edge
            edgesCount++;
        }
    }

    if (edgesCount == N - 1) {
        cout << "Bottleneck Capacity: " << maxEdgeWeight << endl;
    } else {
        cout << "IMPOSSIBLE" << endl;
    }

    return 0;
}