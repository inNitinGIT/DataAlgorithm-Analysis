
#include <bits/stdc++.h>
using namespace std;

class Edge {
public:
    int u, v, weight;

    Edge(int u, int v, int w) {
        this->u = u;
        this->v = v;
        weight = w;
    }
};

class DisjointSet {
    vector<int> parent, sz;

public:
    DisjointSet(int n) {
        parent.resize(n);
        sz.resize(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int findSet(int v) {
        if (parent[v] == v)
            return v;

        return parent[v] = findSet(parent[v]);
    }

    void Union(int a, int b) {
        a = findSet(a);
        b = findSet(b);

        if (a == b)
            return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }
};

class Graph {
    int V;
    vector<Edge> edges;

public:
    Graph(int vertices) {
        V = vertices;
    }

    void addEdge(int u, int v, int w) {
        edges.push_back(Edge(u, v, w));
    }

    void Kruskal() {
        sort(edges.begin(), edges.end(),
             [](Edge a, Edge b) {
                 return a.weight < b.weight;
             });

        DisjointSet ds(V);

        int totalWeight = 0;
        int count = 0;

        cout << "Edges in MST:\n";

        for (auto e : edges) {

            if (ds.findSet(e.u) != ds.findSet(e.v)) {

                cout << e.u << " - " << e.v
                     << " : " << e.weight << endl;

                ds.Union(e.u, e.v);

                totalWeight += e.weight;
                count++;

                if (count == V - 1)
                    break;
            }
        }

        if (count != V - 1) {
            cout << "MST does not exist. Graph is disconnected.\n";
        }
        else {
            cout << "Total MST Weight: " << totalWeight << endl;
        }
    }
};

int main() {
    Graph g(4);

    g.addEdge(0, 1, 1);
    g.addEdge(1, 2, 2);
    g.addEdge(2, 3, 3);
    g.addEdge(0, 3, 4);

    g.Kruskal();

    return 0;
}