/* QUESTION 19: Unique MST Check
Determine if the Minimum Spanning Tree is unique.
Output "YES" if unique, "NO" otherwise.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <climits>

using namespace std;

// Reusing the Second Best MST logic is the easiest way to solve this in an exam.
// If Best MST Weight == Second Best MST Weight, then it is NOT unique.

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
    We calculate the Best MST weight.
    Then we calculate the Second Best MST weight (using the remove-one-edge strategy).
    If Best == Second Best, then there are at least two valid MSTs with the same cost.
    Therefore, it is NOT unique.
    */

    // 1. Calculate Best MST
    DSU dsu(N);
    vector<int> mstEdgeIndices;
    long long bestMST = 0;
    
    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            bestMST += edge.w;
            mstEdgeIndices.push_back(edge.id);
        }
    }

    // 2. Calculate Second Best to compare
    long long secondBestMST = LLONG_MAX;
    
    for(int forbiddenID : mstEdgeIndices) {
        DSU tempDSU(N);
        long long currentWeight = 0;
        int edgesCount = 0;
        
        for(const auto& edge : edges) {
            if(edge.id == forbiddenID) continue;
            
            if(tempDSU.unite(edge.u, edge.v)) {
                currentWeight += edge.w;
                edgesCount++;
            }
        }
        
        if(edgesCount == N - 1) {
            secondBestMST = min(secondBestMST, currentWeight);
        }
    }

    if(secondBestMST == bestMST) 
        cout << "NO (Not Unique)" << endl;
    else 
        cout << "YES (Unique)" << endl;

    return 0;
}