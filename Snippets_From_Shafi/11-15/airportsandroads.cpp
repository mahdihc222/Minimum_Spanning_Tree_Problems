/* QUESTION 12: Airports and Roads
For each of N cities, you can build an Airport with cost A[i].
You can also build roads between cities with cost W.
Find the minimum cost so that every city has access to an airport 
(either it has one, or it is connected by road to a city that has one).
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
        parent.resize(n + 1); // Size N+1 allows using index 0 as Supernode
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

    // 1. Add "Virtual Edges" representing Airport construction
    // We treat building an airport at city 'i' as connecting city 'i' 
    // to a virtual "Sky" node (Node 0) with weight = Airport Cost.
    for(int i = 1; i <= N; ++i) {
        int airportCost;
        cin >> airportCost;
        edges.push_back({0, i, airportCost}); 
    }

    // 2. Add standard road edges
    for(int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    /* EXPLANATION:
    By introducing Node 0, the problem transforms into finding the MST 
    of a graph with N+1 nodes. 
    - If the MST uses edge (0, i), it means we build an airport at i.
    - If the MST uses edge (i, j), it means we build a road.
    Since Node 0 is included in the MST, all components eventually connect to it,
    guaranteeing everyone has airport access.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N); // dsu(N) initializes 0..N, which fits our Virtual Node 0
    long long totalCost = 0;

    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            totalCost += edge.w;
        }
    }

    cout << "Min Total Cost: " << totalCost << endl;

    return 0;
}