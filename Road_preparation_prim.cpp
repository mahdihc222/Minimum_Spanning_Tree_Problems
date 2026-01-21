#include <bits/stdc++.h>
using namespace std;

int main()
{
    char inpfile[50];
    char outpfile[50];
    // freopen((".\\sampleio\\input\\test" + to_string(i) + ".txt").c_str(), "r", stdin);
    // freopen((".\\sampleio\\kruskals\\myout" + to_string(i) + ".txt").c_str(), "w", stdout);
    //freopen(inpfile, "r", stdin);
    //freopen(outpfile, "w", stdout);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n);

    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int root;
    cin >> root;

    priority_queue<pair<pair<int, int>, int>, vector<pair<pair<int, int>, int>>, greater<pair<pair<int, int>, int>>> pq;
    int min_st_cost = 0;
    pq.push({{0, root}, -1});
    vector<bool> vis(n, false);
    vector<pair<int, int>> min_st_edges;
    while (!pq.empty())
    {
        int c = pq.top().first.first;
        int u = pq.top().first.second;
        int p = pq.top().second;
        pq.pop();
        if (vis[u])
            continue;
        vis[u] = true;
        min_st_cost += c;

        if (p != -1)
        {
            min_st_edges.push_back({p, u});
        }

        for (auto it : adj[u])
        {
            int v = it.first;
            int w = it.second;
            if (!vis[v])
            {
                pq.push({{w, v}, u});
            }
        }
    }

    cout << "Total weight " << min_st_cost << endl;
    cout << "Root node " << root << endl;
    for (auto it : min_st_edges)
    {
        cout << it.first << " " << it.second << endl;
    }
}