#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

// DSU Structure to manage connected components
struct DSU
{
    vector<int> parent;
    int num_components;

    // Constructor to initialize DSU
    DSU(int n)
    {
        parent.resize(n + 1);
        // Initialize parent[i] = i
        for (int i = 0; i <= n; ++i)
        {
            parent[i] = i;
        }
        num_components = n;
    }

    // Find function with path compression
    int find(int i)
    {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    // Union function
    void unite(int i, int j)
    {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j)
        {
            parent[root_i] = root_j;
            num_components--;
        }
    }
};

// Global vector to store 11 DSU structures (indices 1 to 10 used)
vector<DSU> dsus;

// Helper function to update DSUs
// When we add an edge with weight w, it effectively exists in all
// logical subgraphs that allow weights >= w.
void update_dsus(int u, int v, int w)
{
    for (int k = w; k <= 10; ++k)
    {
        dsus[k].unite(u, v);
    }
}

int main()
{
    // Optimize I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    if (!(cin >> N >> Q))
        return 0;

    // Initialize 11 DSU structures
    // We reserve space first to avoid reallocation issues, though not strictly necessary with vector<DSU>
    dsus.reserve(11);
    for (int k = 0; k <= 10; ++k)
    {
        dsus.emplace_back(N);
    }

    // Read initial N-1 edges
    // These are treated exactly the same as query updates
    for (int i = 0; i < N - 1; ++i)
    {
        int u, v, c;
        cin >> u >> v >> c;
        update_dsus(u, v, c);
    }

    // Process Queries
    for (int i = 0; i < Q; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;

        // 1. Update the DSU structures with the new edge
        update_dsus(u, v, w);

        // 2. Calculate MST weight
        long long current_mst_weight = 0;
        int prev_count = 0; // Number of edges in MST with weight <= k-1 (initially 0 for k=1)

        for (int k = 1; k <= 10; ++k)
        {
            // Count_k: Number of edges in MST having weight <= k
            // This is equal to N - (Number of Connected Components considering edges <= k)
            int count_k = N - dsus[k].num_components;

            // Edges with weight EXACTLY k = (Edges <= k) - (Edges <= k-1)
            int edges_with_weight_k = count_k - prev_count;

            current_mst_weight += (long long)k * edges_with_weight_k;

            // Prepare for next iteration
            prev_count = count_k;
        }

        cout << current_mst_weight << "\n";
    }
    return 0;
}