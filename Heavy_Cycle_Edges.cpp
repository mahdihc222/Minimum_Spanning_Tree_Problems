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
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    while (true)
    {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0)
            break;
        vector<Edge> edges;
        for (int i = 0; i < m; i++)
        {
            int u, v;
            long long w;
            cin >> u >> v >> w;
            edges.push_back(Edge(u, v, w));
        }
        long long cost = 0;
        vector<Edge> result;
        vector<bool> isIncluded(m, false);
        parent.assign(n + 1, -1);
        ranks.assign(n + 1, 0);
        for (int i = 0; i <= n; i++)
            make_set(i);

        sort(edges.begin(), edges.end());

        for (int i = 0; i < m; i++)
        {
            Edge e = edges[i];
            if (find_set(e.u) != find_set(e.v))
            {
                cost += e.weight;
                result.push_back(e);
                isIncluded[i] = true;
                union_sets(e.u, e.v);
            }
        }
        vector<long long> answer;
        for (int i = 0; i < m; i++)
        {
            if (!isIncluded[i])
                answer.push_back(edges[i].weight);
        }
        if (answer.empty())
            cout << "forest";
        else
            for (int i = 0; i < answer.size(); i++)
            {
                cout << answer[i] << ((i < answer.size() - 1) ? " " : "");
            }

        cout << endl;
    }
}