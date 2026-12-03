#include <iostream>
#include <vector>
#include <stack>
#include <tuple>
#include <algorithm>
#include <numeric>
#include <stdexcept>
using namespace std;

class MinimumSpanningTree {                       // undirected weighted graph
    int n;
    vector<vector<pair<int,int>>> adj;
    vector<tuple<int,int,int>> edges;             // (weight, u, v)

    bool connected() const {                      // stack-based DFS
        if (n == 0) return true;
        vector<bool> visited(n, false);
        stack<int> st;
        int count = 0;
        visited[0] = true;
        st.push(0);
        while (!st.empty()) {
            int u = st.top(); st.pop();
            count++;
            for (auto [v, w] : adj[u])
                if (!visited[v]) { visited[v] = true; st.push(v); }
        }
        return count == n;
    }

    static int findRoot(vector<int>& p, int x) {
        while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    }

public:
    explicit MinimumSpanningTree(int n) : n(n), adj(n) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({w, u, v});
    }

    // throws if the graph is disconnected (no MST exists)
    long long build(vector<tuple<int,int,int>>& result) const {
        if (!connected())
            throw runtime_error("Graph is disconnected -> no MST exists");

        auto sorted = edges;
        sort(sorted.begin(), sorted.end());
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);

        long long total = 0;
        for (auto [w, u, v] : sorted) {
            int a = findRoot(p, u), b = findRoot(p, v);
            if (a != b) {
                p[a] = b;
                result.push_back({u, v, w});
                total += w;
            }
        }
        return total;
    }
};

int main() {
    MinimumSpanningTree g(6);
    int e[][3] = {{0,1,4},{0,2,3},{1,2,1},{1,3,2},{2,3,4},{3,4,2},{4,5,6}};
    for (auto& x : e) g.addEdge(x[0], x[1], x[2]);

    vector<tuple<int,int,int>> mst;
    cout << "MST total = " << g.build(mst) << "\n";      // 14
    for (auto [u, v, w] : mst)
        cout << "  " << u << " - " << v << " (" << w << ")\n";

    MinimumSpanningTree bad(4);                   // node 3 is isolated
    bad.addEdge(0, 1, 1);
    bad.addEdge(1, 2, 2);
    try {
        vector<tuple<int,int,int>> r;
        bad.build(r);
    } catch (const exception& ex) {
        cout << "Error: " << ex.what() << "\n";
    }
    return 0;
}