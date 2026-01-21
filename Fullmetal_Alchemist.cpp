#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <climits>

using namespace std;

// Function to calculate distance between two rows
int get_dist(const string &s1, const string &s2, int m) {
    int max_d = 0;
    for (int k = 0; k < m; k++) {
        max_d = max(max_d, abs(s1[k] - s2[k]));
    }
    return max_d;
}

int main() {
    // Optimize I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<string> grid(n);
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
    }

    // Prim's Algorithm for Dense Graphs
    // min_edge[i] stores the smallest weight to connect node i to the current MST
    vector<int> min_edge(n, INT_MAX);
    vector<bool> visited(n, false);

    // Start from node 0 (arbitrary)
    min_edge[0] = 0;
    
    int max_mst_edge = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;

        // Find the unvisited node with the smallest min_edge value
        for (int v = 0; v < n; v++) {
            if (!visited[v] && (u == -1 || min_edge[v] < min_edge[u])) {
                u = v;
            }
        }

        // If the graph is disconnected (shouldn't happen here), break
        if (min_edge[u] == INT_MAX) break;

        // Add u to MST and update the max cost found so far
        visited[u] = true;
        max_mst_edge = max(max_mst_edge, min_edge[u]);

        // Update neighbors
        for (int v = 0; v < n; v++) {
            if (!visited[v]) {
                int dist = get_dist(grid[u], grid[v], m);
                if (dist < min_edge[v]) {
                    min_edge[v] = dist;
                }
            }
        }
    }

    cout << max_mst_edge << endl;

    return 0;
}