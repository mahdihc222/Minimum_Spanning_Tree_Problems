#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

struct Edge {
    int u, v, w, id;
    bool in_tree;
};

// Sort for Kruskal's
bool compareEdges(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

// Global Graph for DFS
vector<pair<int, int>> adj[1005]; // {neighbor, edge_index_in_vector}
int parent_edge_index[1005];      // To reconstruct the path
int visited[1005];

// DFS to find the cycle and the edges on it
bool findCyclePath(int u, int target, int p = -1) {
    if (u == target) return true;
    visited[u] = 1;
    
    for (auto& edge : adj[u]) {
        int v = edge.first;
        int idx = edge.second;
        if (v != p) {
            parent_edge_index[v] = idx;
            if (findCyclePath(v, target, u)) return true;
        }
    }
    return false;
}

int main() {
    int N, M;
    long long K;
    if (!(cin >> N >> M >> K)) return 0;

    vector<Edge> edges(M);
    for (int i = 0; i < M; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i;
        edges[i].in_tree = false;
    }

    // --- STEP 1: Build Initial MST ---
    sort(edges.begin(), edges.end(), compareEdges);
    
    // Simple DSU
    vector<int> p(N + 1);
    iota(p.begin(), p.end(), 0);
    auto find = [&](int i) { while(i != p[i]) i = p[i]; return i; };
    
    long long current_weight = 0;
    int edges_count = 0;

    for (int i = 0; i < M; i++) {
        int root_u = find(edges[i].u);
        int root_v = find(edges[i].v);
        if (root_u != root_v) {
            p[root_u] = root_v;
            edges[i].in_tree = true;
            current_weight += edges[i].w;
            edges_count++;
        }
    }

    if (edges_count < N - 1) {
        cout << "Graph not connected" << endl;
        return 0;
    }

    long long best_diff = abs(current_weight - K);
    long long best_weight = current_weight;

    // --- STEP 2: Hill Climbing (Swapping Edges) ---
    // We try to improve our tree until we can't get closer to K
    
    bool improved = true;
    while (improved) {
        improved = false;
        
        // Rebuild Adjacency List for the current tree
        for(int i=1; i<=N; i++) adj[i].clear();
        for(int i=0; i<M; i++) {
            if(edges[i].in_tree) {
                adj[edges[i].u].push_back({edges[i].v, i});
                adj[edges[i].v].push_back({edges[i].u, i});
            }
        }

        // We want to find a swap that minimizes distance to K
        int best_in_idx = -1;
        int best_out_idx = -1;
        long long current_best_move_diff = best_diff; // Start with what we have

        // Try adding every edge NOT in the tree
        for (int i = 0; i < M; i++) {
            if (!edges[i].in_tree) {
                // 1. Adding edge 'i' creates a cycle
                // 2. Find the path between u and v in the current tree
                fill(visited, visited + N + 1, 0);
                if (findCyclePath(edges[i].u, edges[i].v)) {
                    
                    // 3. Walk along the path to find the best edge to remove
                    int curr = edges[i].v;
                    while (curr != edges[i].u) {
                        int idx_on_path = parent_edge_index[curr];
                        
                        // Calculate new weight if we swap
                        // New = Old + In_Edge - Out_Edge
                        long long new_w = current_weight + edges[i].w - edges[idx_on_path].w;
                        long long new_diff = abs(new_w - K);

                        // If this swap gets us closer to K than our GLOBAL best
                        if (new_diff < best_diff) {
                            best_diff = new_diff;
                            best_weight = new_w;
                            best_in_idx = i;
                            best_out_idx = idx_on_path;
                            improved = true;
                            // Heuristic: If we found a perfect match or improvement, take it immediately?
                            // For accuracy, we should scan all. For speed, take immediately.
                            // Let's scan all to be safe.
                        }
                        
                        // Traverse up the path
                        // (Note: edges store u,v but direction matters for path reconstruction. 
                        // Simplified here by checking neighbors in adj list logic or simple parent pointers)
                        // In this simple DFS, we just need to find the node on the other side of the edge.
                        // For exact path reconstruction in undirected graph:
                        // The 'parent_edge_index' stored the edge that brought us to 'curr'.
                        // We need to find the node that is the 'other' end of that edge.
                        int u_edge = edges[idx_on_path].u;
                        int v_edge = edges[idx_on_path].v;
                        curr = (curr == u_edge) ? v_edge : u_edge;
                    }
                }
            }
        }

        // Apply the best swap found in this iteration
        if (improved) {
            edges[best_in_idx].in_tree = true;
            edges[best_out_idx].in_tree = false;
            current_weight = best_weight;
            // Loop continues to see if we can improve further
        }
    }

    cout << "Best Weight Found: " << best_weight << endl;
    cout << "Difference from K: " << best_diff << endl;

    return 0;
}