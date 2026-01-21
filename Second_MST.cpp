#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9 + 7;

// --- Edge Structure ---
struct Edge
{
    int u, v, w, id;
    bool in_mst; // Flag to check if this edge is part of the original MST
};

// Sort by weight
bool compareEdges(const Edge &a, const Edge &b)
{
    return a.w < b.w;
}

// --- DSU Structure for Kruskal ---
struct DSU
{
    vector<int> parent;
    DSU(int n)
    {
        parent.resize(n + 1);
        for (int i = 0; i <= n; i++)
            parent[i] = i;
    }
    int find(int i)
    {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }
    bool unite(int i, int j)
    {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j)
        {
            parent[root_i] = root_j;
            return true;
        }
        return false;
    }
};

// Global variables for Graph and Table
vector<pair<int, int>> mst_adj[3005]; // Adjacency list for MST: {neighbor, weight}
int max_path[3005][3005];             // Table to store max edge weight between u and v

// DFS to calculate max edge on path from 'src' to all other nodes
void dfs(int u, int p, int current_max, int src)
{
    max_path[src][u] = current_max;

    for (auto &edge : mst_adj[u])
    {
        int v = edge.first;
        int w = edge.second;
        if (v != p)
        {
            // The max weight to 'v' is max(path to 'u', edge u-v)
            dfs(v, u, max(current_max, w), src);
        }
    }
}

int main()
{
    int N, M;
    if (!(cin >> N >> M))
        return 0;

    vector<Edge> edges(M);
    for (int i = 0; i < M; i++)
    {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i;
        edges[i].in_mst = false;
    }

    // 1. Run Kruskal's to find the Best MST
    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    long long mst_weight = 0;
    int edges_count = 0;

    for (int i = 0; i < M; i++)
    {
        if (dsu.unite(edges[i].u, edges[i].v))
        {
            mst_weight += edges[i].w;
            edges[i].in_mst = true; // Mark as part of MST
            edges_count++;

            // Build the MST graph for DFS step
            mst_adj[edges[i].u].push_back({edges[i].v, edges[i].w});
            mst_adj[edges[i].v].push_back({edges[i].u, edges[i].w});
        }
    }

    // Check if graph is connected
    if (edges_count < N - 1)
    {
        cout << "Graph is not connected, no MST exists." << endl;
        return 0;
    }

    // 2. Precompute max edge on path between ALL pairs (u, v) in the MST
    // We run DFS starting from every node i.
    for (int i = 1; i <= N; i++)
    {
        dfs(i, -1, 0, i);
    }

    // 3. Find the Second Best MST
    long long second_mst_weight = -1; // -1 indicates not found yet
    long long min_diff = 1e18;        // Infinity

    bool found = false;

    // Iterate over all edges NOT in the MST
    for (const auto &e : edges)
    {
        if (!e.in_mst)
        {
            // Cost if we swap this edge in = (MST Cost) + (New Edge) - (Max Edge on Cycle)
            // We use our precomputed max_path table
            long long diff = e.w - max_path[e.u][e.v];

            if (diff < min_diff)
            {
                min_diff = diff;
                second_mst_weight = mst_weight + diff;
                found = true;
            }
        }
    }

    if (found)
    {
        cout << "MST Weight: " << mst_weight << endl;
        cout << "Second MST Weight: " << second_mst_weight << endl;
    }
    else
    {
        cout << "MST Weight: " << mst_weight << endl;
        cout << "No Second MST exists (graph might be a tree)." << endl;
    }

    return 0;
}