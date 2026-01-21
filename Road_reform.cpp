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
        int n;
        long long m, k;
        cin >> n >> m >> k;
        vector<Edge> edges;
        vector<Edge> LEEdges; // less or equal to k weight edges
        vector<Edge> greaterEdges;
        int must_ind;
        long long absDiff = LLONG_MAX;
        for (long long i = 0; i < m; i++)
        {
            int u, v;
            long long s;
            cin >> u >> v >> s;
            edges.push_back(Edge(u, v, s));
            if (s <= k)
            {
                LEEdges.push_back(Edge(u, v, s));
            }
            else
            {
                greaterEdges.push_back(Edge(u, v, s));
            }
            if (abs(k - s) < absDiff)
            {
                absDiff = abs(k - s);
            }
        }

        long long cost = 0;
        vector<Edge> result;
        parent.resize(n + 1);
        ranks.resize(n + 1);
        for (int i = 0; i <= n; i++)
            make_set(i);

        sort(LEEdges.begin(), LEEdges.end());
        reverse(LEEdges.begin(), LEEdges.end());
        // long long change_cost = k - LEEdges[0].weight;
        long long change_cost = 0;
        for (Edge e : LEEdges)
        {
            if (find_set(e.u) != find_set(e.v))
            {
                cost += e.weight;
                result.push_back(e);
                union_sets(e.u, e.v);
            }
        }

        if (result.size() != n - 1)
        {

            sort(greaterEdges.begin(), greaterEdges.end());
            for (Edge e : greaterEdges)
            {
                if (find_set(e.u) != find_set(e.v))
                {
                    change_cost += e.weight - k;
                    cost += e.weight;
                    result.push_back(e);
                    union_sets(e.u, e.v);
                }
            }
        }
        if (change_cost == 0)
        {
            change_cost = absDiff;
        }
        cout << change_cost << endl;
    }
}