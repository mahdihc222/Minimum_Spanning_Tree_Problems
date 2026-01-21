/* QUESTION 17: Connecting Islands
You start with N disconnected islands. 
You are given M bridges in the order they are built (chronological).
Output the index (1-based) of the bridge that finally makes the graph fully connected.
If it never becomes connected, print -1.
*/

#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

// No Edge struct needed for sorting, we process in input order.

class DSU {
    vector<int> parent;
    int components;
public:
    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
        components = n;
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
            components--; 
            return true;
        }
        return false;
    }
    int getComponents() {
        return components;
    }
};

int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;

    /* EXPLANATION:
    We do NOT sort the edges. The problem asks about "time", which implies 
    the input order is fixed.
    We simply iterate through the input. After every unite(), we check 
    if components == 1.
    */

    DSU dsu(N);
    int timeStamp = -1;

    for(int i = 1; i <= M; ++i) { // 1-based time
        int u, v, w; 
        cin >> u >> v >> w; // Weight might be irrelevant, or 'w' represents cost
        
        dsu.unite(u, v);
        
        if(dsu.getComponents() == 1) {
            timeStamp = i;
            break; // Stop as soon as it connects
        }
    }

    cout << timeStamp << endl;

    return 0;
}