// https://cses.fi/problemset/task/1675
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
    Edge(int u, int v, long long w)
    {
        this->u = u;
        this->v = v;
        weight = w;
    }

    bool operator<(Edge const &other)
    {
        return weight < other.weight;
    }
};
int main()
{
    int t;
    cin >> t;
    for (int i = 0; i < t; i++)
    {
        int n, m;
        cin >> n >> m;
        vector<Edge> edges;
        for (int i = 0; i < m; i++)
        {
            int u, v;
            long long w;
            cin >> u >> v >> w;
            w = log2l(w);
            edges.push_back(Edge(u, v, w));
        }
        long long cost = 0;
        vector<Edge> result;
        parent.resize(n + 1);
        ranks.resize(n + 1);
        for (int i = 0; i <= n; i++)
            make_set(i);

        sort(edges.begin(), edges.end());

        for (Edge e : edges)
        {
            if (find_set(e.u) != find_set(e.v))
            {
                cost += e.weight;
                result.push_back(e);
                union_sets(e.u, e.v);
            }
        }
        cout << cost + 1 << endl;
    }
}