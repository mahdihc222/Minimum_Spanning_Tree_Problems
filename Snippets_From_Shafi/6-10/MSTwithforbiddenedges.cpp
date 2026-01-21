/* QUESTION 7: MST with Forbidden Edges
You are given a list of M potential edges. However, P of these edges are 
"hostile" and cannot be used. Find the MST using only valid edges.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <set>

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
    int N, M, P;
    // Input: N, M, and P (number of forbidden edges)
    if (!(cin >> N >> M >> P)) return 0;
    
    // Store forbidden edges in a set for fast lookup
    // We store pair {min(u,v), max(u,v)} to handle undirected nature
    set<pair<int,int>> forbidden;
    for(int i = 0; i < P; ++i) {
        int u, v; 
        cin >> u >> v;
        if(u > v) swap(u, v); 
        forbidden.insert({u, v});
    }

    vector<Edge> edges;
    for(int i = 0; i < M; ++i) {
        int u, v, w; 
        cin >> u >> v >> w;
        
        int u_check = min(u,v);
        int v_check = max(u,v);
        
        // Filter: Only add to our list if NOT in forbidden set
        if(forbidden.find({u_check, v_check}) == forbidden.end()) {
            edges.push_back({u, v, w});
        }
    }

    /* EXPLANATION:
    We filter the input ("Sanitizing the input"). 
    Any edge appearing in the forbidden list is simply ignored and never 
    passed to the sorting or DSU phases. 
    Then we run standard Kruskal's on the clean list.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    long long totalWeight = 0;
    int edgesCount = 0;

    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            totalWeight += edge.w;
            edgesCount++;
        }
    }

    if(edgesCount == N - 1)
        cout << "Cost excluding forbidden: " << totalWeight << endl;
    else
        cout << "IMPOSSIBLE" << endl;

    return 0;
}