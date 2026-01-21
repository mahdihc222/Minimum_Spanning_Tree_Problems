#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function for Modular Exponentiation: (base^exp) % mod
long long power(long long base, long long exp, long long mod)
{
    long long res = 1;
    base %= mod;
    while (exp > 0)
    {
        if (exp % 2 == 1)
            res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

// Structure to represent an edge between two balls
struct Edge
{
    int u, v;
    long long weight;
};

// Comparator to sort edges in descending order (for Maximum Spanning Tree)
bool compareEdges(const Edge &a, const Edge &b)
{
    return a.weight > b.weight;
}

// Disjoint Set Union (DSU) structure for Kruskal's Algorithm
struct DSU
{
    vector<int> parent;
    DSU(int n)
    {
        parent.resize(n);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }
    int find(int i)
    {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]); // Path compression
    }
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
    // Optimize I/O operations
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    long long M;
    if (!(cin >> N >> M))
        return 0;

    vector<long long> A(N);
    for (int i = 0; i < N; i++)
    {
        cin >> A[i];
    }

    // 1. Generate all possible edges
    vector<Edge> edges;
    // We reserve space to avoid reallocations: N*(N-1)/2 edges
    edges.reserve(N * (N - 1) / 2);

    for (int i = 0; i < N; i++)
    {
        for (int j = i + 1; j < N; j++)
        {
            // Calculate weight: (A[i]^A[j] + A[j]^A[i]) % M
            long long w = (power(A[i], A[j], M) + power(A[j], A[i], M)) % M;
            edges.push_back({i, j, w});
        }
    }

    // 2. Sort edges by weight in descending order
    sort(edges.begin(), edges.end(), compareEdges);

    // 3. Kruskal's Algorithm to find MaxST
    DSU dsu(N);
    long long total_score = 0;
    int edges_count = 0;

    for (const auto &edge : edges)
    {
        if (dsu.find(edge.u) != dsu.find(edge.v))
        {
            dsu.unite(edge.u, edge.v);
            total_score += edge.weight;
            edges_count++;
        }
        // Optimization: Stop once we have N-1 edges
        if (edges_count == N - 1)
            break;
    }

    cout << total_score << endl;

    return 0;
}