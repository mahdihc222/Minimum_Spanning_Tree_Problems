/* QUESTION 5: Multi-Source Connection (The Power Grid)
You have K power stations and N-K ordinary cities.
You must connect every city to the grid. 
The MST can grow from ANY power station initially.
*/

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef pair<int, int> pii;

int main() {
    int N, M, K;
    // Input: Nodes, Edges, Number of Stations
    if (!(cin >> N >> M >> K)) return 0;

    vector<int> stations(K);
    for (int i = 0; i < K; ++i) {
        cin >> stations[i];
    }

    vector<vector<pii>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    /* EXPLANATION:
    Standard Prim's starts with one node at distance 0.
    Here, we initialize the Priority Queue with ALL K power stations 
    at distance 0. This simulates a "Supernode" connected to all stations
    with 0 cost. The tree will grow from the cheapest connections available
    from ANY station.
    */

    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vector<int> key(N + 1, 2e9);
    vector<bool> inMST(N + 1, false);

    // Initialize all Power Stations as starting points
    for (int station : stations) {
        key[station] = 0;
        pq.push({0, station});
    }

    int totalWeight = 0;
    // Note: We expect to extract N nodes, but the first K extracts (stations) 
    // will have weight 0.
    
    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (inMST[u]) continue;
        
        inMST[u] = true;
        totalWeight += d;

        for (auto& edge : adj[u]) {
            int weight = edge.first;
            int v = edge.second;
            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                pq.push({key[v], v});
            }
        }
    }

    // Check if all nodes were reached
    bool allConnected = true;
    for (int i = 1; i <= N; ++i) {
        if (!inMST[i]) allConnected = false;
    }

    if (allConnected)
        cout << "Min Cost to Power Grid: " << totalWeight << endl;
    else
        cout << "IMPOSSIBLE" << endl;

    return 0;
}