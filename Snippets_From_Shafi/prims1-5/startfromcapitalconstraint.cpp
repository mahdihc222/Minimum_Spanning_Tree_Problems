/* QUESTION 2: Start from Capital
You are given a graph and a "Capital City" R.
Run Prim's algorithm starting specifically from R. 
Output the Total Cost and the order in which cities are added to the network.
*/

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Pair: {weight, vertex_index}
typedef pair<int, int> pii;

int main() {
    int N, M, Capital;
    // Input: Nodes, Edges, Capital ID
    if (!(cin >> N >> M >> Capital)) return 0;

    vector<vector<pii>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    /* EXPLANATION:
    Standard Prim's logic, but we enforce the initialization:
    Only the Capital has distance 0; all others are infinity.
    We record the order of extraction from the Priority Queue to see 
    how the network expands from the capital.
    */

    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vector<int> key(N + 1, 2e9);
    vector<bool> inMST(N + 1, false);
    vector<int> orderOfAddition;

    // Start specifically from the Capital
    key[Capital] = 0;
    pq.push({0, Capital});

    int totalWeight = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (inMST[u]) continue;
        
        inMST[u] = true;
        totalWeight += d;
        orderOfAddition.push_back(u);

        for (auto& edge : adj[u]) {
            int weight = edge.first;
            int v = edge.second;
            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                pq.push({key[v], v});
            }
        }
    }

    if (orderOfAddition.size() != N) {
        cout << "IMPOSSIBLE (Graph disconnected)" << endl;
    } else {
        cout << "Total Cost: " << totalWeight << endl;
        cout << "Expansion Order: ";
        for (int node : orderOfAddition) cout << node << " ";
        cout << endl;
    }

    return 0;
}