#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

// --- DSU Structure ---
struct DSU {
    vector<int> parent;
    DSU(int n) {
        parent.resize(n + 1);
        for(int i = 0; i <= n; i++) parent[i] = i;
    }
    int find(int i) {
        if(parent[i] == i) return i;
        return parent[i] = find(parent[i]); // Path compression
    }
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if(root_i != root_j) {
            parent[root_i] = root_j;
        }
    }
};

// --- Structures for Edges and Queries ---
struct Edge {
    int u, v, w;
};

struct Query {
    int u, v, w, id;
};

// Comparators for sorting
bool compareEdges(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

bool compareQueries(const Query& a, const Query& b) {
    return a.w < b.w;
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M, Q;
    if (!(cin >> N >> M >> Q)) return 0;

    vector<Edge> edges(M);
    for(int i = 0; i < M; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    vector<Query> queries(Q);
    for(int i = 0; i < Q; i++) {
        cin >> queries[i].u >> queries[i].v >> queries[i].w;
        queries[i].id = i; // Store original index
    }

    // 1. Sort both lists by weight
    sort(edges.begin(), edges.end(), compareEdges);
    sort(queries.begin(), queries.end(), compareQueries);

    DSU dsu(N);
    vector<string> results(Q);
    int edge_idx = 0;

    // 2. Process queries in increasing order of weight
    for(int i = 0; i < Q; i++) {
        int u = queries[i].u;
        int v = queries[i].v;
        int w = queries[i].w;

        // Add all edges from the graph that are strictly lighter than the current query
        while(edge_idx < M && edges[edge_idx].w < w) {
            dsu.unite(edges[edge_idx].u, edges[edge_idx].v);
            edge_idx++;
        }

        // 3. Check connectivity
        if(dsu.find(u) == dsu.find(v)) {
            // Connected via cheaper edges -> New edge is NOT needed
            results[queries[i].id] = "No";
        } else {
            // Not connected via cheaper edges -> New edge connects them -> NEEDED
            results[queries[i].id] = "Yes";
        }
    }

    // Output results in the original order
    for(int i = 0; i < Q; i++) {
        cout << results[i] << "\n";
    }

    return 0;
}