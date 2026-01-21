/* QUESTION 20: Is it an MST?
You are given a graph and a value 'ProposedWeight'.
Verify if 'ProposedWeight' is equal to the actual Minimum Spanning Tree weight.
Output "Correct" or "Incorrect".
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

struct Edge {
    int u, v, w;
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

int main() {
    int N, M;
    long long ProposedWeight;
    // Input: N, M, and the student's claimed MST weight
    if (!(cin >> N >> M >> ProposedWeight)) return 0;

    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    /* EXPLANATION:
    This is the simplest verification. We just run our own correct 
    Standard MST algorithm and compare our result with the input value.
    This runs in O(M log M).
    */

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    long long actualMSTWeight = 0;
    int edgesCount = 0;

    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            actualMSTWeight += edge.w;
            edgesCount++;
        }
    }

    // Check if graph is connected
    if (edgesCount < N - 1) {
        cout << "Graph is disconnected, no MST exists." << endl;
    } else {
        if (actualMSTWeight == ProposedWeight) {
            cout << "Correct" << endl;
        } else {
            cout << "Incorrect (Actual: " << actualMSTWeight << ")" << endl;
        }
    }

    return 0;
}