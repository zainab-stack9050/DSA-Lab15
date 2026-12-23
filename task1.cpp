#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <tuple>
#include <functional>
using namespace std;

struct Edge {
    int u, v, w;
};

//Prim's Algorithm using a min-heap
vector<Edge> prim(const vector<vector<pair<int, int>>>& adj) {
    int n = adj.size();
    vector<bool> visited(n, false);
    vector<Edge> mst;
    // (weight, vertex, parent)
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                   greater<tuple<int, int, int>>> pq;
    pq.push({0, 0, -1});

    while (!pq.empty()) {
        int w, u, p;
        tie(w, u, p) = pq.top();
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;
        if (p != -1) mst.push_back({p, u, w});

        for (auto& nb : adj[u]) {
            int v = nb.first, weight = nb.second;
            if (!visited[v]) pq.push({weight, v, u});
        }
    }
    return mst;
}

//Disjoint Set used by Kruskal
int findRoot(vector<int>& parent, int x) {
    if (parent[x] != x) parent[x] = findRoot(parent, parent[x]);
    return parent[x];
}

// Kruskal's Algorithm
vector<Edge> kruskal(int n, vector<Edge> edges) {
    stable_sort(edges.begin(), edges.end(),
                [](const Edge& a, const Edge& b) { return a.w < b.w; });
    vector<int> parent(n);
    for (int i = 0; i < n; i++) parent[i] = i;

    vector<Edge> mst;
    for (auto& e : edges) {
        int a = findRoot(parent, e.u);
        int b = findRoot(parent, e.v);
        if (a != b) {           // no cycle
            parent[a] = b;
            mst.push_back(e);
        }
    }
    return mst;
}

int printMST(const string& name, const vector<Edge>& mst) {
    int total = 0;
    cout << "\n" << name << " MST edges:\n";
    for (auto& e : mst) {
        cout << e.u << " - " << e.v << "  (weight " << e.w << ")\n";
        total += e.w;
    }
    cout << "Total cost (" << name << "): " << total << "\n";
    return total;
}

//sorting edges with smaller vertex first so two sets can be compared
vector<tuple<int, int, int>> normalize(const vector<Edge>& mst) {
    vector<tuple<int, int, int>> s;
    for (auto& e : mst) s.push_back({min(e.u, e.v), max(e.u, e.v), e.w});
    sort(s.begin(), s.end());
    return s;
}

int main() {
    int n, m;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj(n);
    vector<Edge> edges;

    cout << "Enter each edge (u v w):\n";
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }

    vector<Edge> p = prim(adj);
    vector<Edge> k = kruskal(n, edges);

    int costP = printMST("Prim", p);
    int costK = printMST("Kruskal", k);

    cout << "\nComparison:\n";
    cout << "Same MST cost: " << (costP == costK ? "Yes" : "No") << "\n";
    cout << "Identical edge sets: "
         << (normalize(p) == normalize(k) ? "Yes" : "No") << "\n";
    return 0;
}