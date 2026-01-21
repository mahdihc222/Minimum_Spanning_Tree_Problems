/* QUESTION 9: Reliability-Based Prim's
Connections have a "Success Probability" P (0.0 to 1.0).
Find a spanning tree that MAXIMIZES the total reliability (Product of P).
*/

#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>

using namespace std;

// Pair: {probability, vertex_index}
typedef pair<double, int> pdi;

int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<vector<pdi>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        double p;
        cin >> u >> v >> p;
        adj[u].push_back({p, v});
        adj[v].push_back({p, u});
    }

    // Max-Priority Queue for probabilities
    priority_queue<pdi> pq;
    vector<double> key(N + 1, -1.0);
    vector<bool> inMST(N + 1, false);

    // Start with probability 1.0 at root (neutral element for multiplication)
    // Wait, Prim's keys represent the edge weight to connect to the tree.
    // For the root, it's effectively 1.0 (connected to itself).
    key[1] = 1.0; 
    pq.push({1.0, 1});

    double totalReliability = 1.0; 
    // Note: In Prim's, 'total' usually sums edge weights. 
    // Here we need the product of the edges *used* in the MST.
    // However, tracking the product inside the loop is tricky because 
    // we might update keys.
    // Better strategy: Just run Prim's to pick edges, then multiply.
    // Or, keep it simple: The 'key' stores the best edge P to connect node 'v'.
    
    // Actually, Prim's selects the best edge for each node. 
    // We can multiply the edge weights as we "lock" them in (inMST = true).
    
    // Correct initialization for expansion:
    // We push {1.0, 1} to start.
    // When we pop {p, u}, 'p' is the probability of the edge connecting u to the MST.
    // For the root, this dummy edge is 1.0.

    int nodesCount = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        double p = pq.top().first;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        
        // Multiply total reliability by the edge used to connect this node
        // (Skip the dummy root probability of 1.0 to avoid confusion, though 1.0 is harmless)
        if (u != 1) { 
            totalReliability *= p;
        }
        nodesCount++;

        for (auto& edge : adj[u]) {
            double prob = edge.first;
            int v = edge.second;
            
            // Greedy: We want larger probabilities
            if (!inMST[v] && prob > key[v]) {
                key[v] = prob;
                pq.push({key[v], v});
            }
        }
    }

    if (nodesCount == N)
        cout << "Max Reliability: " << fixed << setprecision(5) << totalReliability << endl;
    else
        cout << "IMPOSSIBLE" << endl;

    return 0;
}