/* QUESTION 3: Minimum Product Spanning Tree
Given positive edge weights, find the spanning tree that minimizes the product 
of edge weights instead of the sum. Output the product modulo 10^9 + 7.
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
    if (!(cin >> N >> M)) return 0;

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    /* EXPLANATION:
    Math property: log(a * b) = log(a) + log(b).
    Minimizing the product is mathematically equivalent to minimizing the sum of logarithms.
    Since log(x) is a strictly increasing function for x > 0, the relative order 
    of edges remains the same (a < b implies log(a) < log(b)).
    Therefore, the Standard MST (Min Sum) algorithm also yields the Minimum Product MST.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    long long product = 1;
    long long MOD = 1e9 + 7;
    int edgesCount = 0;

    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            product = (product * edge.w) % MOD;
            edgesCount++;
        }
    }

    if (edgesCount == N - 1) {
        cout << "Min Product: " << product << endl;
    } else {
        cout << "IMPOSSIBLE" << endl;
    }

    return 0;
}