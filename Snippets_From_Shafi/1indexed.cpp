//hackerrank

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Edge {// the destination vertex and  weight of the path
public:
    int to;
    int weight;
};

class Node {//is used  for the PQ to store vertices and their current minimun distance from  MST
public:
    int u;
    int dist;
    bool operator>(const Node& other) const {
        return dist > other.dist;
    }
};

int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<vector<Edge>> adj(N+1);
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int root;
    cin >> root;

    // vector<int> parent(N, -1);
    // vector<int> key(N, 2e9);
    // vector<bool> inMST(N, false);
    vector<int> parent(N + 1, -1);
vector<int> key(N + 1, 2e9);
vector<bool> inMST(N + 1, false);
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    key[root] = 0;
    pq.push({root, 0});

    int totalWeight = 0;
    vector<pair<int, int>> mstEdges;

    while (!pq.empty()) {
        int u = pq.top().u;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        totalWeight += key[u];
        
        if (parent[u] != -1) {
            mstEdges.push_back({parent[u], u});
        }

        for (auto& edge : adj[u]) {
            int v = edge.to;
            int weight = edge.weight;
            if (!inMST[v] && weight < key[v]) {
                parent[v] = u;
                key[v] = weight;
                pq.push({v, key[v]});
            }
        }
    }

    cout <<  totalWeight << endl;
    // cout << "Root node " << root << endl;
    // for (auto& edge : mstEdges) {
    //     cout << edge.first << " " << edge.second << endl;
    // }

    return 0;
}