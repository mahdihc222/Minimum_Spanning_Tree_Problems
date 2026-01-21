/* QUESTION 3: Dynamic Node Addition
You already have a stable network of N servers.
A new server (N+1) is installed. You are given the costs to connect (N+1) 
to various existing servers.
Find the minimum cost to attach this new server to the existing network.
(Hint: This is just one step of Prim's logic).
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    // Input: N (existing nodes), M (connections from new node to old nodes)
    if (!(cin >> N >> M)) return 0;

    /* EXPLANATION:
    Since the existing N nodes are already connected in an MST, 
    adding the (N+1)th node simply requires finding the single cheapest edge 
    connecting (N+1) to ANY of the existing N nodes.
    This runs in O(M) time, which is effectively O(N).
    */

    int minCost = INT_MAX;
    int bestConnection = -1;

    for (int i = 0; i < M; ++i) {
        int existingNode, cost;
        cin >> existingNode >> cost;
        
        if (cost < minCost) {
            minCost = cost;
            bestConnection = existingNode;
        }
    }

    if (bestConnection != -1) {
        cout << "Connect new server to Node " << bestConnection 
             << " with cost " << minCost << endl;
    } else {
        cout << "IMPOSSIBLE (No connections available)" << endl;
    }

    return 0;
}