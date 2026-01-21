#include <bits/stdc++.h>
using namespace std;

vector<int> parent, ranks;

void make_set(int v)
{
    parent[v] = v;
    ranks[v] = 0;
}

int find_set(int v)
{
    if (v == parent[v])
        return v;
    return parent[v] = find_set(parent[v]);
}

void union_sets(int a, int b)
{
    a = find_set(a);
    b = find_set(b);
    if (a != b)
    {
        if (ranks[a] < ranks[b])
            swap(a, b);
        parent[b] = a;
        if (ranks[a] == ranks[b])
            ranks[a]++;
    }
}

struct Edge
{
    int u, v;
    long long weight;
    Edge(int u, int v, long long weight)
    {
        this->u = u;
        this->v = v;
        this->weight = weight;
    }

    bool operator<(Edge const &other)
    {
        return weight < other.weight;
    }
};

int main()
{
    int n, m;
    cin >> n >> m;
    vector<Edge> edges;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        int w;
        cin >> u >> v >> w;
        edges.push_back(Edge(u, v, w));
    }

    sort(edges.begin(), edges.end());
    bool isPossible = false;
    long long minDiff = LLONG_MAX;
    for (int i = 0; i <= (m - n + 1); i++)
    {
        parent.assign(n + 1,0);
        ranks.assign(n + 1,0);
        for (int k = 1; k <= n; k++)
            make_set(k);
        int edge_count = 0;
        int j = i;
        for (j = i; j < m; j++)
        {
            if (find_set(edges[j].u) != find_set(edges[j].v))
            {
                edge_count++;
                union_sets(edges[j].u, edges[j].v);
            }
            if (edge_count == n - 1)
                break;
        }
        if (edge_count == n - 1)
        {
            minDiff = min(minDiff, edges[j].weight - edges[i].weight);
        }
    }
    if (minDiff != LLONG_MAX)
        cout << "YES" << endl
             << minDiff << endl;
    else
        cout << "NO" << endl;
}