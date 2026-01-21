/* QUESTION 13: Geometric MST (Manhattan Distance)
Given N points on a 2D plane, connect them all with minimum total cost.
The cost to connect two points (x1, y1) and (x2, y2) is |x1 - x2| + |y1 - y2|.
(Constraints: N <= 200)
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <cmath>

using namespace std;

struct Edge {
    int u, v, w;
};

struct Point {
    int x, y, id;
};

bool compareEdges(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

class DSU {
    vector<int> parent;
public:
    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
            return true;
        }
        return false;
    }
};

int main() {
    int N;
    if (!(cin >> N)) return 0;

    vector<Point> points(N);
    for(int i = 0; i < N; ++i) {
        cin >> points[i].x >> points[i].y;
        points[i].id = i + 1; // 1-based indexing
    }

    /* EXPLANATION:
    Since N is small (<= 200), we can create a "Dense Graph".
    We calculate the edge weight between EVERY pair of points.
    Total edges = N * (N-1) / 2. For N=200, Edges ~ 20,000.
    Standard Kruskal's handles this easily.
    */

    vector<Edge> edges;
    for(int i = 0; i < N; ++i) {
        for(int j = i + 1; j < N; ++j) {
            int dist = abs(points[i].x - points[j].x) + abs(points[i].y - points[j].y);
            edges.push_back({points[i].id, points[j].id, dist});
        }
    }

    sort(edges.begin(), edges.end(), compareEdges);

    DSU dsu(N);
    long long totalCost = 0;
    
    for(const auto& edge : edges) {
        if(dsu.unite(edge.u, edge.v)) {
            totalCost += edge.w;
        }
    }

    cout << "Min Manhattan Cost: " << totalCost << endl;

    return 0;
}