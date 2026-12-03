#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
using namespace std;

class PrimGraph {                                 // always undirected
    int n;
    vector<vector<pair<int,int>>> adj;            // (neighbor, weight)
public:
    explicit PrimGraph(int n) : n(n), adj(n) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // returns total weight; fills mst with (parent, node, weight)
    long long prim(int start, vector<tuple<int,int,int>>& mst, bool& spansAll) const {
        vector<bool> visited(n, false);
        priority_queue<tuple<int,int,int>,
                       vector<tuple<int,int,int>>, greater<>> pq;  // (w, node, parent)
        long long total = 0;
        int taken = 0;

        pq.push({0, start, -1});
        while (!pq.empty()) {
            auto [w, u, p] = pq.top(); pq.pop();
            if (visited[u]) continue;
            visited[u] = true;
            taken++;
            if (p != -1) {
                mst.push_back({p, u, w});
                total += w;
            }
            for (auto [v, wt] : adj[u])
                if (!visited[v]) pq.push({wt, v, u});
        }
        spansAll = (taken == n);
        return total;
    }
};

int main() {
    PrimGraph g(6);
    int e[][3] = {{0,1,4},{0,2,3},{1,2,1},{1,3,2},{2,3,4},{3,4,2},{4,5,6}};
    for (auto& x : e) g.addEdge(x[0], x[1], x[2]);

    vector<tuple<int,int,int>> mst;
    bool spansAll;
    long long total = g.prim(0, mst, spansAll);

    cout << "Prim MST edges:\n";
    for (auto [u, v, w] : mst)
        cout << "  " << u << " - " << v << " (" << w << ")\n";
    // 0-2(3), 2-1(1), 1-3(2), 3-4(2), 4-5(6)
    cout << "Total weight: " << total << "\n";    // 14
    if (!spansAll) cout << "Graph is disconnected: this is only a spanning forest.\n";
    return 0;
}