#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

// Structure to represent an edge
struct Edge
{
    int u, v;
    long long w;
    int id; // To store the original 1-based index
};

// Disjoint Set Union (DSU) structure to manage connectivity
struct DSU
{
    vector<int> parent;

    DSU(int n)
    {
        parent.resize(n + 1);
        // Initialize parent of each node to itself
        iota(parent.begin(), parent.end(), 0);
    }

    // Find representative with path compression
    int find(int i)
    {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    // Unite two sets. Returns true if they were different, false otherwise.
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

// Comparators for sorting
bool compareEdgesDescending(const Edge &a, const Edge &b)
{
    return a.w > b.w;
}

bool compareEdgesAscending(const Edge &a, const Edge &b)
{
    return a.w < b.w;
}

int main()
{
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    long long s;
    if (!(cin >> n >> m >> s))
        return 0;

    vector<Edge> all_edges(m);
    for (int i = 0; i < m; ++i)
    {
        cin >> all_edges[i].u >> all_edges[i].v >> all_edges[i].w;
        all_edges[i].id = i + 1; // Store 1-based index
    }

    // --- Step 1: Identify MaxST edges ---
    // We create a copy to sort, so we preserve original order if needed (though not strictly necessary)
    vector<Edge> sorted_edges = all_edges;
    sort(sorted_edges.begin(), sorted_edges.end(), compareEdgesDescending);

    DSU dsu(n);
    // Vector to mark if an edge (by ID) is part of the MaxST
    vector<bool> is_in_mst(m + 1, false);

    for (const auto &edge : sorted_edges)
    {
        // If connecting this edge merges two components, it's part of the MaxST
        if (dsu.unite(edge.u, edge.v))
        {
            is_in_mst[edge.id] = true;
        }
    }

    // --- Step 2: Collect Candidates for deletion ---
    // Any edge NOT in the MaxST is a candidate.
    vector<Edge> candidates;
    for (const auto &edge : all_edges)
    {
        if (!is_in_mst[edge.id])
        {
            candidates.push_back(edge);
        }
    }

    // --- Step 3: Greedily delete cheapest candidates ---
    // We want to maximize the COUNT of deleted edges, so we pick smallest weights.
    sort(candidates.begin(), candidates.end(), compareEdgesAscending);

    vector<int> deleted_indices;
    long long current_cost = 0;

    for (const auto &edge : candidates)
    {
        if (current_cost + edge.w <= s)
        {
            current_cost += edge.w;
            deleted_indices.push_back(edge.id);
        }
        else
        {
            // Optimization: Since candidates are sorted ascending,
            // if we can't afford this one, we can't afford any heavier ones.
            break;
        }
    }

    // --- Step 4: Output results ---
    cout << deleted_indices.size() << "\n";
    for (size_t i = 0; i < deleted_indices.size(); ++i)
    {
        cout << deleted_indices[i] << (i == deleted_indices.size() - 1 ? "" : " ");
    }
    cout << "\n";

    return 0;
}