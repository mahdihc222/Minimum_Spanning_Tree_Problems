/* QUESTION 10: Critical Edges Count
Count how many edges are "critical". An edge is critical if removing it 
strictly increases the MST weight or makes the MST impossible.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <climits>

using namespace std;

struct Edge {
    int u, v, w;
    int id; // Unique ID to identify edges
};

bool compareEdges(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

class DSU {
    vector<int> parent;
public:
    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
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
            return true;
        }
        return false;
    }
};

// Helper function to calculate MST weight excluding a specific edge ID
long long getMSTWeight(int N, const vector<Edge>& edges, int skipID) {
    DSU dsu(N);
    long long weight = 0;
    int count = 0;
    for(const auto& edge : edges) {
        if(edge.id == skipID) continue; // SKIP THIS EDGE
        
        if(dsu.unite(edge.u, edge.v)) {
            weight += edge.w;
            count++;
        }
    }
    if(count < N - 1) return -1; // -1 indicates disconnected
    return weight;
}

int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i; // Assign ID
    }

    /* EXPLANATION:
    1. Calculate the standard MST weight (Base Weight).
    2. Identify which edges are part of this Base MST.
    3. For each edge in the Base MST:
       - Temporarily remove it.
       - Re-calculate MST.
       - If the new MST is heavier or impossible, the edge is Critical.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    // Step 1: Find Base MST and store the IDs of edges used
    DSU dsu(N);
    long long baseMSTWeight = 0;
    vector<int> mstEdgeIDs;
    
    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            baseMSTWeight += edge.w;
            mstEdgeIDs.push_back(edge.id);
        }
    }

    // Step 2: Check criticality for each edge in the MST
    int criticalCount = 0;
    for(int id : mstEdgeIDs) {
        long long newWeight = getMSTWeight(N, edges, id);
        
        // If disconnected (-1) or heavier, it's critical
        if(newWeight == -1 || newWeight > baseMSTWeight) {
            criticalCount++;
        }
    }

    cout << "Critical Edges: " << criticalCount << endl;

    return 0;
}