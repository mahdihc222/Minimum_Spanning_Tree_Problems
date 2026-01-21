#include <bits/stdc++.h>
using namespace std;

int main()
{
    int t;
    cin >> t;
    for (int i = 1; i <= t; i++)
    {
        int n;
        cin >> n;
        vector<bool> has_electricity(n, false);
        string s;
        cin >> s;
        for (int i = 0; i < s.size(); i++)
        {
            if (s[i] == '1')
                has_electricity[i] = true;
        }
        vector<long long> x_coord(n);
        vector<vector<pair<int, long long>>> adj(n);

        for (int i = 0; i < n; i++)
        {
            cin >> x_coord[i];
        }
        for (int i = 0; i < n; i++)
        {
            if (i > 0)
            {
                adj[i].push_back({i-1,x_coord[i] - x_coord[i - 1]});
            }
            if (i < n - 1)
            {
                adj[i].push_back({i+1,x_coord[i + 1] - x_coord[i]});
            }
        }

        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        long long min_st_cost = 0;
        for (int i = 0; i < n; i++)
        {
            if (has_electricity[i])
                pq.push({0, i});
        }
        has_electricity.assign(n, false);
        while (!pq.empty())
        {
            long long c = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            if (has_electricity[u])
                continue;
            has_electricity[u] = true;
            min_st_cost += c;

            for (auto it : adj[u])
            {
                int v = it.first;
                long long w = it.second;
                if (!has_electricity[v])
                {
                    pq.push({w, v});
                }
            }
        }

        cout << min_st_cost << endl;
    }
}