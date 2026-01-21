/* QUESTION 6: Node-Weighted Prim's
Every server has a "boot-up" cost C[v] and connections have a latency W.
The cost of adding server 'v' to the tree via 'u' is: W(u, v) + C[v].
Find the Minimum Spanning Tree cost.
*/

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Pair: {cost, vertex_index}
typedef pair<int, int> pii;

int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;

    // Read Boot-up costs for each node (1-based index)
    vector<int> nodeCost(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> nodeCost[i];
    }

    vector<vector<pii>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    // Min-Priority Queue
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vector<int> key(N + 1, 2e9);
    vector<bool> inMST(N + 1, false);

    // Start from Node 1. 
    // Initial cost is just Node 1's own boot-up cost (if applicable to root)
    // or 0 if root is free. Let's assume standard logic: 
    // The "edge" to enter root costs its boot-up cost.
    key[1] = nodeCost[1]; 
    pq.push({key[1], 1});

    long long totalWeight = 0;
    int edgesCount = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        totalWeight += d;
        edgesCount++; // Counting nodes added

        for (auto& edge : adj[u]) {
            int w = edge.first;
            int v = edge.second;
            
            // KEY VARIATION:
            // The cost to connect to 'v' is EdgeWeight + NodeCost[v]
            int costToConnect = w + nodeCost[v];

            if (!inMST[v] && costToConnect < key[v]) {
                key[v] = costToConnect;
                pq.push({key[v], v});
            }
        }
    }

    if (edgesCount == N)
        cout << "Node-Weighted MST Cost: " << totalWeight << endl;
    else
        cout << "IMPOSSIBLE" << endl;

    return 0;
}