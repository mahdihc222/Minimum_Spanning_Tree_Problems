/* QUESTION 11: The Power Plant Problem
You have N cities and M roads. K specific cities already have Power Stations.
You need to select a set of roads with minimum total cost such that every city 
is connected (directly or indirectly) to at least one city with a Power Station.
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
    // Input: Cities (N), Roads (M), Number of Power Stations (K)
    if (!(cin >> N >> M >> K)) return 0;

    vector<int> stations(K);
    for(int i = 0; i < K; ++i) {
        cin >> stations[i];
    }

    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    /* EXPLANATION:
    We use the "Supernode" (or Virtual Node) concept.
    Imagine a virtual node "0" that represents "The Power Grid".
    We conceptually connect every Power Station city to Node 0 with weight 0.
    In the DSU, this simply means we 'unite' all Power Station cities together 
    before processing any roads. They form a single "Powered" component.
    Then we run Kruskal's to connect all other cities to this component.
    */

    DSU dsu(N);

    // Unite all power stations into one component immediately
    // We can unite stations[0] with stations[1], stations[1] with stations[2], etc.
    for(size_t i = 1; i < stations.size(); ++i) {
        dsu.unite(stations[i-1], stations[i]);
    }

    sort(edges.begin(), edges.end(), compareEdges);

    long long totalCost = 0;
    
    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            totalCost += edge.w;
        }
    }

    // Since we pre-united stations, checking if the graph is "connected" 
    // means checking if there is only 1 component left in the DSU.
    int components = 0;
    for(int i = 1; i <= N; ++i) {
        if(dsu.find(i) == i) components++;
    }

    if(components == 1)
        cout << "Min Cost to Power All Cities: " << totalCost << endl;
    else
        cout << "IMPOSSIBLE" << endl;

    return 0;
}