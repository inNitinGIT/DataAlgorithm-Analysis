#include <iostream>
#include <vector>
#include <stack>

using namespace std;

void dfsIterative(int start, const vector<vector<int>>& adj, int V) {
    vector<bool> visited(V, false);
    stack<int> st;

    st.push(start);

    while (!st.empty()) {
        int node = st.top();
        st.pop();

        // Process only if not already visited
        if (!visited[node]) {
            visited[node] = true;
            cout << node << " ";

            // Push neighbors in reverse order so the smallest neighbor is popped first
            for (int i = adj[node].size() - 1; i >= 0; --i) {
                int neighbor = adj[node][i];
                if (!visited[neighbor]) {
                    st.push(neighbor);
                }
            }
        }
    }
}

int main() {
    int V = 5;
    vector<vector<int>> adj(V);

    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);
    addEdge(2, 4);

    cout << "DFS Traversal (Iterative): ";
    dfsIterative(0, adj, V); // Output: 0 1 3 4 2
    cout << endl;

    return 0;
}