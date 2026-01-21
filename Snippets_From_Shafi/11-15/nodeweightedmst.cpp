/* QUESTION 14: Node Weighted MST
Each city has a "Tax" cost associated with entering it.
You are given road weights W. However, the actual cost to build a road
between u and v is: W + Tax[u] + Tax[v].
Find the MST with these modified costs.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

struct Edge
{
    int u, v, w;
};

bool compareEdges(const Edge &a, const Edge &b)
{
    return a.w < b.w;
}

class DSU
{
    vector<int> parent;

public:
    DSU(int n)
    {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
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

int main()
{
    int N, M;
    if (!(cin >> N >> M))
        return 0;

    // Read node taxes
    vector<int> taxes(N + 1);
    for (int i = 1; i <= N; ++i)
    {
        cin >> taxes[i];
    }

    /* EXPLANATION:
    We simply modify the edge weights as we read them.
    The core MST algorithm (Kruskal's) remains exactly the same.
    We just preprocess the weights based on the problem logic.
    New Weight = Base Weight + Tax(u) + Tax(v).
    */

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i].u = u;
        edges[i].v = v;
        edges[i].w = w + taxes[u] + taxes[v]; // Apply transformation
    }

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    long long totalCost = 0;

    for (const auto &edge : edges)
    {
        if (dsu.unite(edge.u, edge.v))
        {
            totalCost += edge.w;
        }
    }

    cout << "Min Cost (Including Taxes): " << totalCost << endl;

    return 0;
}

/*
2. The "Other" Problem (Where you might be confused)You might be thinking of the problem: "Find a Spanning Tree that minimizes $\sum W_{edges} + \sum Tax_{nodes}$" (where you pay the tax exactly once per city, just to include it in the network).If that were the problem, your logic would be flawed.Since a Spanning Tree must include every node exactly once, the term $\sum Tax_{nodes}$ is a constant.It doesn't matter which edges you pick; the total tax bill is always the same.Solution: You would ignore the taxes completely inside the algorithm, run a standard MST on W only, and add the total tax sum at the very end.*/