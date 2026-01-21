/* QUESTION 10: MST on a Grid (Labyrinth)
Given a grid with Walls (#) and Servers (S).
Find the minimum cable length to connect all Servers.
Distance between servers is the shortest path on the grid.
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>
#include <climits>

using namespace std;

struct Point {
    int r, c;
};

// BFS to find shortest distance from start point to all other reachable points
void bfs(const vector<string>& grid, Point start, int serverIdx, 
         vector<vector<pair<int, int>>>& adj, const vector<vector<int>>& serverMap) {
    int R = grid.size();
    int C = grid[0].size();
    vector<vector<int>> dist(R, vector<int>(C, -1));
    queue<Point> q;

    q.push(start);
    dist[start.r][start.c] = 0;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        Point curr = q.front();
        q.pop();

        // If we found another server (and it's not the starting one)
        // Add an edge to our graph
        int foundServerIdx = serverMap[curr.r][curr.c];
        if (foundServerIdx != -1 && foundServerIdx != serverIdx) {
            // Edge from serverIdx to foundServerIdx with weight dist
            adj[serverIdx].push_back({dist[curr.r][curr.c], foundServerIdx});
        }

        for (int i = 0; i < 4; ++i) {
            int nr = curr.r + dr[i];
            int nc = curr.c + dc[i];

            if (nr >= 0 && nr < R && nc >= 0 && nc < C && 
                grid[nr][nc] != '#' && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[curr.r][curr.c] + 1;
                q.push({nr, nc});
            }
        }
    }
}

int main() {
    int R, C;
    if (!(cin >> R >> C)) return 0;

    vector<string> grid(R);
    vector<Point> servers;
    vector<vector<int>> serverMap(R, vector<int>(C, -1));

    for (int i = 0; i < R; ++i) {
        cin >> grid[i];
        for (int j = 0; j < C; ++j) {
            if (grid[i][j] == 'S') {
                serverMap[i][j] = servers.size();
                servers.push_back({i, j});
            }
        }
    }

    int numServers = servers.size();
    vector<vector<pair<int, int>>> adj(numServers);

    // Step 1: Build the graph by running BFS from each server
    // (Note: For very large grids, this part is heavy, but standard for this problem type)
    for (int i = 0; i < numServers; ++i) {
        bfs(grid, servers[i], i, adj, serverMap);
    }

    // Step 2: Run Prim's on the graph of servers
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> key(numServers, INT_MAX);
    vector<bool> inMST(numServers, false);

    key[0] = 0;
    pq.push({0, 0});

    int totalLen = 0;
    int connectedCnt = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        totalLen += d;
        connectedCnt++;

        for (auto& edge : adj[u]) {
            int weight = edge.first;
            int v = edge.second;
            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                pq.push({key[v], v});
            }
        }
    }

    if (connectedCnt == numServers)
        cout << "Min Cable Length: " << totalLen << endl;
    else
        cout << "IMPOSSIBLE" << endl;

    return 0;
}