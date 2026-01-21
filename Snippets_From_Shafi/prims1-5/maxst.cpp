/* QUESTION 4: Maximum Bandwidth Path (MaxST)
Find a Spanning Tree that MAXIMIZES the total weight.
(Useful for maximizing bandwidth capacity in a network).
Implement using Prim's Algorithm.
*/

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Pair: {weight, vertex_index}
typedef pair<int, int> pii;

int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<vector<pii>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    /* EXPLANATION:
    To find the Maximum Spanning Tree, we use Prim's algorithm but:
    1. Use a MAX-Priority Queue (default in C++) instead of Min-PQ.
    2. Initialize keys to -1 (or min integer) instead of infinity.
    3. Update if (weight > key[v]).
    */

    // Default priority_queue is a Max-Heap (largest element on top)
    priority_queue<pii> pq;
    vector<int> key(N + 1, -1);
    vector<bool> inMST(N + 1, false);

    // Start from Node 1
    key[1] = 0;
    pq.push({0, 1}); // {weight, node}

    long long totalWeight = 0;
    int nodesConnected = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        int w = pq.top().first;
        pq.pop();

        if (inMST[u]) continue;
        
        inMST[u] = true;
        totalWeight += w;
        nodesConnected++;

        for (auto& edge : adj[u]) {
            int weight = edge.first;
            int v = edge.second;
            // Greedily pick LARGER weights
            if (!inMST[v] && weight > key[v]) {
                key[v] = weight;
                pq.push({key[v], v});
            }
        }
    }

    if (nodesConnected == N)
        cout << "Max Spanning Tree Weight: " << totalWeight << endl;
    else
        cout << "IMPOSSIBLE" << endl;

    return 0;
}