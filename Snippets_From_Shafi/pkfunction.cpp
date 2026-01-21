#include <bits/stdc++.h>
using namespace std;

using ll = long long;

/* ===================== PRIM'S ALGORITHM ===================== */
void primMST(int N, vector<vector<pair<int,ll>>> &adj, int root) {
    const ll INF = (1LL << 60);

    vector<ll> key(N, INF);
    vector<int> parent(N, -1);
    vector<bool> inMST(N, false);

    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;

    key[root] = 0;
    pq.push({0, root});

    while (!pq.empty()) {
        auto [cost, u] = pq.top();
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;

        for (auto [v, w] : adj[u]) {
            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
                pq.push({w, v});
            }
        }
    }

    ll totalWeight = 0;
    for (int i = 0; i < N; i++) {
        if (i != root) {
            if (parent[i] == -1) {
                cout << "Graph is not connected\n";
                return;
            }
            totalWeight += key[i];
        }
    }

    cout << "Prim's MST\n";
    cout << "Total weight " << totalWeight << "\n";
    cout << "Root node " << root << "\n";
    for (int i = 0; i < N; i++) {
        if (parent[i] != -1)
            cout << parent[i] << " " << i << "\n";
    }
    cout << "\n";
}

/* ===================== KRUSKAL'S ALGORITHM ===================== */
struct DSU {
    vector<int> parent, size;

    DSU(int n) {
        parent.resize(n);
        size.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;

        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

void kruskalMST(int N, vector<tuple<ll,int,int>> &edges) {
    sort(edges.begin(), edges.end());

    DSU dsu(N);
    ll totalWeight = 0;
    vector<pair<int,int>> mstEdges;

    for (auto [w, u, v] : edges) {
        if (dsu.unite(u, v)) {
            totalWeight += w;
            mstEdges.push_back({u, v});
        }
    }

    if ((int)mstEdges.size() != N - 1) {
        cout << "Graph is not connected\n";
        return;
    }

    cout << "Kruskal's MST\n";
    cout << "Total weight " << totalWeight << "\n";
    for (auto [u, v] : mstEdges)
        cout << u << " " << v << "\n";
    cout << "\n";
}

/* ===================== MAIN FUNCTION ===================== */
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<pair<int,ll>>> adj(N);
    vector<tuple<ll,int,int>> edges;

    for (int i = 0; i < M; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({w, u, v});
    }

    int root;
    cin >> root;

    primMST(N, adj, root);
    kruskalMST(N, edges);

    return 0;
}
