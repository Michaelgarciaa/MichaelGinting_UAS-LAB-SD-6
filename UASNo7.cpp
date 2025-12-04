#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <algorithm> 
using namespace std;

struct Edge {
    string to;
    int weight;
};

map<string, vector<Edge>> graph;

void addEdge(string from, string to, int weight) {
    graph[from].push_back({to, weight});
    graph[to].push_back({from, weight});
}

void dijkstra(string start, string goal) {
    map<string, int> dist;
    map<string, string> prev;

    for (auto &city : graph) dist[city.first] = INT_MAX;
    dist[start] = 0;

    priority_queue<pair<int,string>, vector<pair<int,string>>, greater<pair<int,string>>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [currentDist, currentVertex] = pq.top();
        pq.pop();

        if (currentVertex == goal) break;

        for (auto &edge : graph[currentVertex]) {
            int newDist = currentDist + edge.weight;
            if (newDist < dist[edge.to]) {
                dist[edge.to] = newDist;
                prev[edge.to] = currentVertex;
                pq.push({newDist, edge.to});
            }
        }
    }

    vector<string> path;
    for (string at = goal; at != ""; at = prev[at]) {
        path.push_back(at);
        if (at == start) break;
    }

    reverse(path.begin(), path.end());

    // Output
    for (int i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i != path.size() - 1) cout << " -> ";
    }
    cout << endl << "Total Jarak: " << dist[goal] << " km" << endl;
}

int main() {
    // Tambah edge sesuai tabel
    addEdge("Medan", "Tebing Tinggi", 70);
    addEdge("Medan", "Brastagi", 60);
    addEdge("Tebing Tinggi", "Pematangsiantar", 50);
    addEdge("Brastagi", "Sidikalang", 90);
    addEdge("Brastagi", "Pematangsiantar", 80);
    addEdge("Pematangsiantar", "Parapat", 45);
    addEdge("Pematangsiantar", "Sidikalang", 65);
    addEdge("Sidikalang", "Parapat", 120);

    string start, goal;
    cout << "Masukkan Kota Asal: ";
    cin >> start;
    cout << "Masukkan Kota Tujuan: ";
    cin >> goal;

    dijkstra(start, goal);

    return 0;
}