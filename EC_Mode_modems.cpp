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
    long double weight;
    Edge(int u, int v, long double w)
    {
        this->u = u;
        this->v = v;
        weight = w;
    }

    bool operator<(Edge const &other) const
    {
        return weight < other.weight;
    }
};
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    for (int ae = 0; ae < t; ae++)
    {
        int n, r, W, U, V;
        cin >> n >> r >> W >> U >> V;
        vector<pair<int, int>> points;
        for (int i = 0; i < n; i++)
        {
            int x, y;
            cin >> x >> y;
            points.push_back({x, y});
        }

        vector<Edge> uedges;
        vector<Edge> oedges;
        for (int i = 0; i < n; i++)
        {
            auto p1 = points[i];
            for (int j = i + 1; j < n; j++)
            {
                auto p2 = points[j];

                long double dx = p1.first - p2.first;
                long double dy = p1.second - p2.second;
                long double dist = sqrt(dx * dx + dy * dy);
                if (dist <= r)
                    uedges.push_back(Edge(i, j, dist));
                else
                    oedges.push_back(Edge(i, j, dist));
            }
        }
        long double cost = 0;
        vector<Edge> result;
        parent.resize(n + 1);
        ranks.assign(n + 1, 0);
        for (int k = 0; k <= n; k++)
            make_set(k);

        sort(uedges.begin(), uedges.end());
        sort(oedges.begin(), oedges.end());
        long double ucost = 0;
        long double ocost = 0;
        int ind = 0;
        vector<vector<pair<int, long double>>> adj(n);
        for (Edge e : uedges)
        {
            if (find_set(e.u) != find_set(e.v))
            {
                ucost += e.weight;
                result.push_back(e);
                adj[e.u].push_back({e.v, e.weight});
                adj[e.v].push_back({e.u, e.weight});
                union_sets(e.u, e.v);
            }
        }

        if (result.size() != n - 1)
        {
            for (Edge e : oedges)
            {
                if (find_set(e.u) != find_set(e.v))
                {
                    ocost += e.weight;
                    result.push_back(e);
                    union_sets(e.u, e.v);
                }
            }
        }
        int edges_to_remove = W - 1;
        while (edges_to_remove > 0 && !result.empty())
        {
            Edge e = result.back();
            result.pop_back();

            if (e.weight > r)
            {
                ocost -= e.weight;
            }
            else
            {
                ucost -= e.weight;
            }
            edges_to_remove--;
        }
        // if (W > 1)
        // {
        //     vector<int> vertices;
        //     vector<bool> hasModem(n, false);
        //     while (W != 0 && ucost >= 0)
        //     {
        //         long double maxD = 0;
        //         if (vertices.size() == 0)
        //         {
        //             // initially put two modems replacing highest cost cable
        //             auto e = result.back();
        //             vertices.push_back(e.u);
        //             vertices.push_back(e.v);
        //             hasModem[e.u] = true;
        //             hasModem[e.v] = true;
        //             maxD = e.weight;
        //             result.pop_back();
        //             W -= 2;
        //         }
        //         else
        //         {
        //             if (W > 1)
        //                 maxD = result.back().weight / 2;
        //             int ind = -1;
        //             for (auto p : vertices)
        //             {
        //                 for (auto nxt : adj[p])
        //                 {
        //                     if (nxt.second > maxD && !hasModem[nxt.first])
        //                     {
        //                         maxD = nxt.second;
        //                         ind = nxt.first;
        //                     }
        //                 }
        //             }
        //             if (ind == -1)
        //             {
        //                 auto e = result.back();
        //                 vertices.push_back(e.u);
        //                 vertices.push_back(e.v);
        //                 hasModem[e.u] = true;
        //                 hasModem[e.v] = true;
        //                 maxD = e.weight;
        //                 result.pop_back();
        //                 W -= 2;
        //             }
        //             else
        //             {
        //                 vertices.push_back(ind);
        //                 hasModem[ind] = true;
        //                 if (maxD == result.back().weight)
        //                 {
        //                     result.pop_back();
        //                 }
        //                 W--;
        //             }
        //         }
        //         if (ocost != 0)
        //         {
        //             ocost -= maxD;
        //         }
        //         else
        //         {
        //             ucost -= maxD;
        //         }
        //     }
        // }
        cout << fixed << setprecision(3) << "Caso #" << ae + 1 << ": " << ucost * U << " " << ocost * V << endl;
    }
}