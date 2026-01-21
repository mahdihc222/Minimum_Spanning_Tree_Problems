/* QUESTION 4: The Stable Network
Select a subset of edges to connect all servers such that the difference 
between the highest latency connection and the lowest latency connection 
in your subset is minimized.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <climits>

using namespace std;

struct Edge {
    int u, v, w;
};

bool compareEdges(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

class DSU {
    vector<int> parent;
    int components;
public:
    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
        components = n; // Start with N isolated components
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
            components--; // Decrease component count
            return true;
        }
        return false;
    }
    int getComponents() {
        return components;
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
    We sort edges by weight. Then we iterate through every edge 'i' as the 
    starting "minimum" edge. For each 'i', we continue adding edges j (where j >= i)
    until the graph becomes connected (1 component). 
    This "sliding window" approach checks every possible range of edge weights.
    */

    sort(edges.begin(), edges.end(), compareEdges);

    int minDifference = INT_MAX;
    bool possible = false;

    for (int i = 0; i < M; ++i) {
        DSU dsu(N);
        
        // Optimization: If remaining edges are fewer than N-1, we can't connect the graph
        if (M - i < N - 1) break; 

        for (int j = i; j < M; ++j) {
            dsu.unite(edges[j].u, edges[j].v);

            // Check if fully connected
            if (dsu.getComponents() == 1) {
                int currentDiff = edges[j].w - edges[i].w;
                if (currentDiff < minDifference) {
                    minDifference = currentDiff;
                }
                possible = true;
                break; // Found the best Max for this specific Min, move to next Min
            }
        }
    }

    if (possible) {
        cout << minDifference << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}