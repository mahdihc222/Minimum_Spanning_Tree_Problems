/**
 * Problem: CSES - MST Edge Check
 * Approach: Kruskal's Algorithm with Batch Processing for equal weights
 */
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

// Structure to represent an edge
struct Edge
{
    int u, v, w, id;

    // Sort edges by weight in ascending order
    bool operator<(const Edge &other) const
    {
        return w < other.w;
    }
};

// Disjoint Set Union (DSU) structure for efficient connectivity checks
struct DSU
{
    vector<int> parent;

    DSU(int n)
    {
        parent.resize(n + 1);
        // Initialize parent of each node to itself
        iota(parent.begin(), parent.end(), 0);
    }

    // Find function with Path Compression
    int find(int i)
    {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    // Unite function
    void unite(int i, int j)
    {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j)
        {
            parent[root_i] = root_j;
        }
    }
};

int main()
{
    // Optimize I/O operations for speed
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m))
        return 0;

    vector<Edge> edges(m);
    for (int i = 0; i < m; i++)
    {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        // Store original index to print answers in correct order later
        edges[i].id = i;
    }

    // Step 1: Sort all edges by weight
    sort(edges.begin(), edges.end());

    DSU dsu(n);
    vector<string> results(m);

    int i = 0;
    while (i < m)
    {
        int j = i;

        // Step 2: Identify the batch of edges with the exact same weight
        while (j < m && edges[j].w == edges[i].w)
        {
            j++;
        }

        // Step 3 (Check Phase):
        // Check connectivity for all edges in this batch against the DSU
        // which currently ONLY contains edges strictly lighter than the current weight.
        for (int k = i; k < j; k++)
        {
            if (dsu.find(edges[k].u) != dsu.find(edges[k].v))
            {
                results[edges[k].id] = "YES";
            }
            else
            {
                results[edges[k].id] = "NO";
            }
        }

        // Step 4 (Unite Phase):
        // Now that we've checked everyone in this weight class,
        // add them all to the DSU to prepare for heavier edges.
        for (int k = i; k < j; k++)
        {
            dsu.unite(edges[k].u, edges[k].v);
        }

        // Move to the next batch
        i = j;
    }

    // Print results in the original input order
    for (const string &res : results)
    {
        cout << res << "\n";
    }

    return 0;
}