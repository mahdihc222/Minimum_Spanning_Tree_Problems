#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

// Structure to store road construction details
struct RoadType {
    long long a; // step size
    long long c; // cost
};

// Comparator to sort roads by cost (cheapest first)
bool compareRoads(const RoadType& x, const RoadType& y) {
    return x.c < y.c;
}

// Helper function for Greatest Common Divisor
long long gcd(long long a, long long b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

void solve() {
    long long N;
    int M;
    
    // Check if input exists
    if (!(cin >> N >> M)) return;

    vector<RoadType> roads(M);
    for (int i = 0; i < M; ++i) {
        cin >> roads[i].a >> roads[i].c;
    }

    // Sort roads based on cost to apply Greedy Strategy
    sort(roads.begin(), roads.end(), compareRoads);

    long long current_gcd = N;
    long long total_cost = 0;

    for (const auto& road : roads) {
        // If we have already connected all cities (GCD is 1), stop early
        if (current_gcd == 1) break;

        long long next_gcd = gcd(current_gcd, road.a);

        // If this road type helps reduce the number of connected components
        if (next_gcd < current_gcd) {
            // The number of edges required is the difference in component counts
            long long edges_needed = current_gcd - next_gcd;
            
            total_cost += edges_needed * road.c;
            
            // Update the state
            current_gcd = next_gcd;
        }
    }

    // If current_gcd is 1, the graph is fully connected
    if (current_gcd == 1) {
        cout << total_cost << endl;
    } else {
        cout << -1 << endl;
    }
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    solve();
    
    return 0;
}