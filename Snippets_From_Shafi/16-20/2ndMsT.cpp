/* QUESTION 18: Second Best MST
Find the spanning tree with the second smallest total weight.
(It might have the same weight as the MST if multiple MSTs exist).
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <climits>

using namespace std;

struct Edge {
    int u, v, w, id;
};

bool compareEdges(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

class DSU {
    vector<int> parent;
    int count;
public:
    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
        count = n;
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
            count--;
            return true;
        }
        return false;
    }
    int getComponents() { return count; }
};

int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i;
    }

    sort(edges.begin(), edges.end(), compareEdges);

    /* EXPLANATION:
    1. Find the Best MST. Store the IDs of the edges used in it.
    2. To find the Second Best, we iterate through each edge used in the Best MST,
       temporarily REMOVE it (forbid it), and calculate a new MST.
    3. The minimum of these "modified MSTs" is the Second Best.
    (Note: This is O(N * E), which is fine for N <= 200).
    */

    // Step 1: Best MST
    DSU dsu(N);
    vector<int> mstEdgeIndices;
    int bestMST = 0;
    
    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            bestMST += edge.w;
            mstEdgeIndices.push_back(edge.id);
        }
    }
    
    if(dsu.getComponents() > 1) {
        cout << "Graph not connected" << endl;
        return 0;
    }

    // Step 2: Second Best
    int secondBestMST = INT_MAX;
    
    for(int forbiddenID : mstEdgeIndices) {
        DSU tempDSU(N);
        int currentWeight = 0;
        int edgesCount = 0;
        
        for(const auto& edge : edges) {
            if(edge.id == forbiddenID) continue; // Skip one specific edge
            
            if(tempDSU.unite(edge.u, edge.v)) {
                currentWeight += edge.w;
                edgesCount++;
            }
        }
        
        if(edgesCount == N - 1) { // If it formed a valid tree
            secondBestMST = min(secondBestMST, currentWeight);
        }
    }

    if(secondBestMST == INT_MAX) cout << "No Second Best MST exists" << endl;
    else cout << "Second Best MST: " << secondBestMST << endl;

    return 0;
}