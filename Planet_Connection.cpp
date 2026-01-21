#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <numeric>

using namespace std;

// Structure to store planet details
struct Planet
{
    int id;
    int x, y, z;
};

// Structure to store edge details for Kruskal's
struct Edge
{
    int u, v;
    int weight;
};

// Comparator for sorting Edges
bool compareEdges(const Edge &a, const Edge &b)
{
    return a.weight < b.weight;
}

// DSU Structure for Kruskal's Algorithm
struct DSU
{
    vector<int> parent;
    DSU(int n)
    {
        parent.resize(n);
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
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    if (!(cin >> N))
        return 0;

    vector<Planet> planets(N);
    for (int i = 0; i < N; i++)
    {
        planets[i].id = i;
        cin >> planets[i].x >> planets[i].y >> planets[i].z;
    }

    vector<Edge> edges;
    edges.reserve(3 * N);

    // 1. Sort by X and add adjacent edges
    sort(planets.begin(), planets.end(), [](const Planet &a, const Planet &b)
         { return a.x < b.x; });
    for (int i = 0; i < N - 1; i++)
    {
        edges.push_back({planets[i].id, planets[i + 1].id, abs(planets[i].x - planets[i + 1].x)});
    }

    // 2. Sort by Y and add adjacent edges
    sort(planets.begin(), planets.end(), [](const Planet &a, const Planet &b)
         { return a.y < b.y; });
    for (int i = 0; i < N - 1; i++)
    {
        edges.push_back({planets[i].id, planets[i + 1].id, abs(planets[i].y - planets[i + 1].y)});
    }

    // 3. Sort by Z and add adjacent edges
    sort(planets.begin(), planets.end(), [](const Planet &a, const Planet &b)
         { return a.z < b.z; });
    for (int i = 0; i < N - 1; i++)
    {
        edges.push_back({planets[i].id, planets[i + 1].id, abs(planets[i].z - planets[i + 1].z)});
    }

    // 4. Kruskal's Algorithm
    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    long long total_cost = 0;
    int edges_count = 0;

    for (const auto &edge : edges)
    {
        if (dsu.unite(edge.u, edge.v))
        {
            total_cost += edge.weight;
            edges_count++;
        }
    }

    cout << total_cost << endl;

    return 0;
}