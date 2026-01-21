/* QUESTION 1: Dense Graph Manhattan MST
Given N points on a 2D plane, connect them with minimum cost using Manhattan Distance.
Since the graph is dense (every point connects to every other), implement 
Prim's Algorithm in O(N^2) time WITHOUT using a Priority Queue.
*/

#include <iostream>
#include <vector>
#include <cmath>
#include <climits>

using namespace std;

struct Point {
    int x, y;
};

int manhattan(const Point& a, const Point& b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main() {
    int N;
    if (!(cin >> N)) return 0;

    vector<Point> points(N);
    for (int i = 0; i < N; ++i) {
        cin >> points[i].x >> points[i].y;
    }

    /* EXPLANATION:
    For dense graphs (where E approx V^2), using a Priority Queue makes Prim's 
    slower (O(V^2 log V)) due to the overhead of many push operations.
    Instead, we use a simple array 'min_dist' and iterate linearly to find the 
    closest node. This guarantees O(N^2) complexity, which is optimal here.
    */

    // min_dist[i] stores the smallest weight to connect node 'i' to the current MST
    vector<int> min_dist(N, INT_MAX);
    vector<bool> inMST(N, false);
    
    // Start from node 0
    min_dist[0] = 0;
    int totalWeight = 0;

    // Loop N times to add N nodes to the MST
    for (int i = 0; i < N; ++i) {
        int u = -1;
        int bestDist = INT_MAX;

        // Step 1: Find the unvisited node with the smallest min_dist
        // This linear scan is efficient for dense graphs
        for (int v = 0; v < N; ++v) {
            if (!inMST[v] && min_dist[v] < bestDist) {
                bestDist = min_dist[v];
                u = v;
            }
        }

        if (u == -1) break; // Should not happen in a connected graph

        inMST[u] = true;
        totalWeight += bestDist;

        // Step 2: Update neighbors (all other nodes)
        for (int v = 0; v < N; ++v) {
            if (!inMST[v]) {
                int weight = manhattan(points[u], points[v]);
                if (weight < min_dist[v]) {
                    min_dist[v] = weight;
                }
            }
        }
    }

    cout << "Min Cost (Dense Prim's): " << totalWeight << endl;

    return 0;
}