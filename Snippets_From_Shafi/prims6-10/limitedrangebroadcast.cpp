/* QUESTION 8: Limited Range Broadcast
A source server (Node 1) starts the broadcast.
Nodes have (x, y) coordinates.
You can ONLY form an edge between u and v if their Manhattan distance <= R.
Find the MST cost using Prim's.
*/

#include <iostream>
#include <vector>
#include <cmath>
#include <climits>

using namespace std;

struct Point {
    int x, y;
};

int getDist(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main() {
    int N, R;
    if (!(cin >> N >> R)) return 0;

    vector<Point> points(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> points[i].x >> points[i].y;
    }

    // Since this is geometric and likely dense, we use O(N^2) Array-Prim's
    // BUT with the added constraint of Range R.

    vector<int> min_dist(N + 1, INT_MAX);
    vector<bool> inMST(N + 1, false);
    
    min_dist[1] = 0; // Source is Node 1
    int totalWeight = 0;
    int nodesConnected = 0;

    for (int i = 1; i <= N; ++i) {
        int u = -1;
        int best = INT_MAX;

        // Find closest node
        for (int v = 1; v <= N; ++v) {
            if (!inMST[v] && min_dist[v] < best) {
                best = min_dist[v];
                u = v;
            }
        }

        if (u == -1 || min_dist[u] == INT_MAX) break; // Cannot reach any more nodes

        inMST[u] = true;
        totalWeight += best;
        nodesConnected++;

        // Update neighbors
        for (int v = 1; v <= N; ++v) {
            if (!inMST[v]) {
                int d = getDist(points[u], points[v]);
                
                // VARIATION: Check Range R
                if (d <= R && d < min_dist[v]) {
                    min_dist[v] = d;
                }
            }
        }
    }

    if (nodesConnected == N)
        cout << "Broadcast Tree Cost: " << totalWeight << endl;
    else
        cout << "IMPOSSIBLE (Some nodes out of range)" << endl;

    return 0;
}