#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class DijkstraGraph {
    int n;
    bool directed;
    vector<vector<pair<int,int>>> adj;            // (neighbor, weight)
    static constexpr long long INF = 1e18;
public:
    DijkstraGraph(int n, bool directed) : n(n), directed(directed), adj(n) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        if (!directed) adj[v].push_back({u, w});
    }

    void run(int src, vector<long long>& dist, vector<int>& parent) const {
        dist.assign(n, INF);
        parent.assign(n, -1);
        priority_queue<pair<long long,int>,
                       vector<pair<long long,int>>, greater<>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;            // stale entry
            for (auto [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
    }

    static vector<int> path(const vector<int>& parent, int target) {
        vector<int> p;
        for (int v = target; v != -1; v = parent[v]) p.push_back(v);
        reverse(p.begin(), p.end());
        return p;
    }
};

int main() {
    DijkstraGraph g(6, false);                    // undirected
    int e[][3] = {{0,1,4},{0,2,3},{1,2,1},{1,3,2},{2,3,4},{3,4,2},{4,5,6}};
    for (auto& x : e) g.addEdge(x[0], x[1], x[2]);

    vector<long long> dist; vector<int> parent;
    g.run(0, dist, parent);
    cout << "Distances from 0: ";
    for (auto d : dist) cout << d << " ";         // 0 4 3 6 8 14
    cout << "\nPath 0->5: ";
    for (int v : DijkstraGraph::path(parent, 5)) cout << v << " ";
    cout << "\n";

    DijkstraGraph dg(4, true);                    // directed
    dg.addEdge(0,1,2); dg.addEdge(1,2,3); dg.addEdge(2,0,1); dg.addEdge(2,3,4);
    dg.run(0, dist, parent);
    cout << "Directed distances: ";
    for (auto d : dist) cout << d << " ";         // 0 2 5 9
    cout << "\n";
    return 0;
}