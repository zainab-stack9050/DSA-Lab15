#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <functional>
using namespace std;

void dijkstra(const vector<vector<pair<int, int>>>& adj, int src, int dest,
              int blockU, int blockV) {
    int n = adj.size();
    vector<int> dist(n, INT_MAX);
    vector<int> parent(n, -1);
    // min-heap of (distance, node)
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;      //outdated entry
        if (u == dest) break;           //shortest path found

        for (auto& nb : adj[u]) {
            int v = nb.first, w = nb.second;

            //skip the blocked road in both directions 
            if ((u == blockU && v == blockV) || (u == blockV && v == blockU))
                continue;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[dest] == INT_MAX) {
        cout << "No route available\n";
        return;
    }

    // rebuild route from destination back to source
    vector<int> path;
    for (int x = dest; x != -1; x = parent[x]) path.push_back(x);
    reverse(path.begin(), path.end());

    cout << "Shortest Travel Time: " << dist[dest] << " minutes\n";
    cout << "Route: ";
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << path[i];
    }
    cout << "\n";
}

int main() {
    int V, E;
    cout << "Enter number of intersections and roads: ";
    cin >> V >> E;

    vector<vector<pair<int, int>>> adj(V);
    cout << "Enter each road (u v time):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int src, dest;
    cout << "Enter source and destination: ";
    cin >> src >> dest;

    int blockU, blockV;
    cout << "Enter blocked road u v (-1 -1 for none): ";
    if (!(cin >> blockU >> blockV)) blockU = blockV = -1;

    cout << "\n";
    dijkstra(adj, src, dest, blockU, blockV);
    return 0;
}