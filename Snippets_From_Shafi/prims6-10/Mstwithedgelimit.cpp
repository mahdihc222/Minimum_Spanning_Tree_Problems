/* QUESTION 7: MST with Edge Limit
Find the Minimum Spanning Tree, but you must STOP if any single edge 
exceeds a latency limit L. (i.e., ignore all edges with weight > L).
If the graph cannot be connected under this constraint, output -1.
*/

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef pair<int, int> pii;

int main() {
    int N, M, Limit;
    // Input: Nodes, Edges, Latency Limit
    if (!(cin >> N >> M >> Limit)) return 0;

    vector<vector<pii>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        // Optimization: We can filter here, but let's do it in the loop for logic clarity
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vector<int> key(N + 1, 2e9);
    vector<bool> inMST(N + 1, false);

    key[1] = 0;
    pq.push({0, 1});

    long long totalWeight = 0;
    int nodesCount = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        totalWeight += d;
        nodesCount++;

        for (auto& edge : adj[u]) {
            int weight = edge.first;
            int v = edge.second;

            // VARIATION: Strict check against Limit
            if (weight > Limit) continue;

            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                pq.push({key[v], v});
            }
        }
    }

    if (nodesCount == N)
        cout << "MST Cost with Limit " << Limit << ": " << totalWeight << endl;
    else
        cout << "IMPOSSIBLE (Graph disconnected under limit)" << endl;

    return 0;
}