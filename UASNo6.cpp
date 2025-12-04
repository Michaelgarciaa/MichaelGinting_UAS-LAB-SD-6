#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, meter, cost;
};

int main() {
    int V, E, start;
    cin >> V >> E >> start;

    vector<Edge> edges(E);
    for(int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].meter >> edges[i].cost;
    }

    vector<int> dist(V, INT_MAX), price(V, INT_MAX), parent(V, -1);
    dist[start] = price[start] = 0;

    for(int i = 0; i < V-1; i++) {
        for(auto &e : edges) {
            if(dist[e.u] != INT_MAX && dist[e.u] + e.meter < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.meter;
                parent[e.v] = e.u;
            }
            if(price[e.u] != INT_MAX && price[e.u] + e.cost < price[e.v]) {
                price[e.v] = price[e.u] + e.cost;
            }
        }
    }

    cout << "Jarak (meter): ";
    for(int d : dist) cout << d << " ";
    cout << endl;

    cout << "Biaya (rupiah): ";
    for(int p : price) cout << p << " ";
    cout << endl;

    // Rekonstruksi jalur
    int goal = V-1;
    vector<int> path;
    for(int at = goal; at != -1; at = parent[at]) path.insert(path.begin(), at);

    cout << "Jalur ke kos " << goal << ": ";
    for(int i = 0; i < path.size(); i++) {
        cout << path[i];
        if(i < path.size() - 1) cout << " -> ";
    }
    cout << endl;

    return 0;
}