# Graph Algorithms in C++

A collection of independent C++17 implementations of core graph algorithms. Each algorithm lives in its own file, with its own class and its own `main()`, so any file can be compiled and run on its own.

## Contents

1. [Project structure](#project-structure)
2. [How to compile and run](#how-to-compile-and-run)
3. [Quick reference](#quick-reference)
4. [Graph basics](#graph-basics)
5. [BFS](#1-breadth-first-search-bfs)
6. [Dijkstra](#2-dijkstras-algorithm)
7. [Prim](#3-prims-algorithm)
8. [Kruskal](#4-kruskals-algorithm)
9. [Minimum Spanning Tree](#5-minimum-spanning-tree-mst)
10. [Is the graph connected?](#6-is-the-graph-connected)
11. [Is the graph disconnected?](#7-is-the-graph-disconnected)
12. [Choosing the right algorithm](#choosing-the-right-algorithm)
13. [Additional algorithms worth knowing](#additional-algorithms-worth-knowing)
14. [Common mistakes](#common-mistakes)

---

## Project structure

```
.
├── Bfs
|    |── Bfs.cpp
├── Dfs
|    |── Dfs.cpp
├── Dijkstra
|    |── dijasktra.cpp
├── Kruskal
|    |── kruskal.cpp
├── MinimumSpanningTree
|    |── mst.cpp
├── Prims
|    |── prims.cpp
├── is_connectedGraph
|    |── icg.cpp
├── is_disconnectedGraph
|    |── idg.cpp
└── README.md
```

## How to compile and run

```bash
g++ -std=c++17 bfs.cpp -o bfs && ./bfs
g++ -std=c++17 dijkstra.cpp -o dijkstra && ./dijkstra
g++ -std=c++17 prim.cpp -o prim && ./prim
g++ -std=c++17 kruskal.cpp -o kruskal && ./kruskal
g++ -std=c++17 mst.cpp -o mst && ./mst
g++ -std=c++17 is_connected.cpp -o is_connected && ./is_connected
g++ -std=c++17 is_disconnected.cpp -o is_disconnected && ./is_disconnected
```

C++17 is required because the code uses structured bindings (`auto [a, b]`).

## Quick reference

| File | Data structure | Undirected | Directed | Time complexity |
|---|---|---|---|---|
| `bfs.cpp` | Queue | ✅ | ✅ | O(V + E) |
| `dijkstra.cpp` | Min-heap | ✅ | ✅ (no negative weights) | O((V + E) log V) |
| `prim.cpp` | Min-heap | ✅ | ❌ | O(E log V) |
| `kruskal.cpp` | Sort + DSU | ✅ | ❌ | O(E log E) |
| `mst.cpp` | Stack (check) + DSU | ✅ | ❌ | O(V + E + E log E) |
| `is_connected.cpp` | Stack | ✅ | ✅ (weak and strong) | O(V + E) |
| `is_disconnected.cpp` | Queue | ✅ | ✅ (weak) | O(V + E) |

V = number of vertices, E = number of edges.

## Graph basics

| Term | Meaning |
|---|---|
| Undirected graph | An edge `u - v` can be travelled both ways |
| Directed graph | An edge `u -> v` can be travelled one way only |
| Weighted graph | Each edge has a cost (distance, time, price) |
| Connected (undirected) | A path exists between every pair of nodes |
| Weakly connected (directed) | Connected if edge directions are ignored |
| Strongly connected (directed) | Every node can reach every other node following the arrows |
| Component | A maximal group of nodes that are connected to each other |
| Spanning tree | A subgraph that connects all nodes using exactly V - 1 edges and no cycles |

### Sample graph used in all examples (undirected, weighted)

```
Edges: 0-1 (4), 0-2 (3), 1-2 (1), 1-3 (2), 2-3 (4), 3-4 (2), 4-5 (6)
```

Adjacency list representation used throughout:

```cpp
vector<vector<pair<int,int>>> adj;   // adj[u] = {(neighbor, weight), ...}
```

---

## 1. Breadth-First Search (BFS)

**File:** `bfs.cpp` | **Data structure:** Queue

### How it works
BFS explores a graph level by level. It visits the start node, then all of its neighbors, then all of their unvisited neighbors, and so on.

1. Mark the start node visited and push it into a queue.
2. Pop the front node `u` from the queue.
3. For each unvisited neighbor `v` of `u`, mark it visited and push it.
4. Repeat until the queue is empty.

Because a queue is first in, first out, nodes closer to the start are always processed before nodes farther away.

```
BFS(start):
    visited[start] = true
    queue.push(start)
    while queue not empty:
        u = queue.pop_front()
        for v in neighbors(u):
            if not visited[v]:
                visited[v] = true
                queue.push(v)
```

**Example result (sample graph, start = 0):** `0 1 2 3 4 5`

### Complexity
- Time: O(V + E)
- Space: O(V)

### Works on
- ✅ Undirected graphs
- ✅ Directed graphs (visits only nodes reachable from the start)

### Practical uses
- Shortest path in an **unweighted** graph (fewest edges)
- Social networks: friends-of-friends, degrees of separation
- Web crawlers: visit pages level by level
- Shortest path in grids and mazes
- GPS and network broadcast: finding all nodes within k hops
- Checking bipartiteness (2-colouring)

### Where it cannot be used
- ❌ Shortest path in a **weighted** graph: BFS counts edges, not weights. Use Dijkstra instead.
- ❌ Graphs with negative weights where the cheapest path is needed
- ❌ In a directed graph, it will not find nodes that cannot be reached from the start, even if they exist

---

## 2. Dijkstra's Algorithm

**File:** `dijkstra.cpp` | **Data structure:** Min-heap (priority queue)

### How it works
Dijkstra finds the shortest path from one source to every other node in a weighted graph. It is a greedy algorithm: it always finalises the closest unfinalised node next.

1. Set `dist[source] = 0` and every other distance to infinity.
2. Push `(0, source)` into a min-heap.
3. Pop the node `u` with the smallest distance.
4. For every edge `u -> v` with weight `w`: if `dist[u] + w < dist[v]`, update `dist[v]` and push `(dist[v], v)`.
5. Repeat until the heap is empty. Skip stale heap entries (where the popped distance is larger than the recorded `dist[u]`).

```
Dijkstra(source):
    dist[all] = INF; dist[source] = 0
    heap.push((0, source))
    while heap not empty:
        (d, u) = heap.pop_min()
        if d > dist[u]: continue
        for (v, w) in neighbors(u):
            if dist[u] + w < dist[v]:
                dist[v] = dist[u] + w
                parent[v] = u
                heap.push((dist[v], v))
```

**Example result (sample graph, source = 0):** distances `0 4 3 6 8 14`, and the path 0 -> 5 is `0 2 1 3 4 5`.

### Complexity
- Time: O((V + E) log V) with a binary heap
- Space: O(V + E)

### Works on
- ✅ Undirected graphs
- ✅ Directed graphs
- Weights must be **non-negative**

### Practical uses
- GPS and map navigation (shortest or fastest route)
- Network routing protocols (OSPF, IS-IS)
- Flight and train route planning
- Game AI pathfinding (often as A* with a heuristic)
- Finding the cheapest way to deliver goods between locations

### Where it cannot be used
- ❌ Graphs with **negative edge weights**: the greedy assumption breaks. Use Bellman-Ford.
- ❌ Graphs with negative cycles (shortest path is undefined). Bellman-Ford can at least detect them.
- ❌ All-pairs shortest paths in one run (you would need to run it V times, or use Floyd-Warshall)
- Overkill for unweighted graphs: plain BFS is faster

---

## 3. Prim's Algorithm

**File:** `prim.cpp` | **Data structure:** Min-heap

### How it works
Prim builds a Minimum Spanning Tree by growing a single tree from a start vertex. At each step it adds the cheapest edge that connects the tree to a node not yet in the tree.

1. Start from any node and push `(0, start, -1)` into a min-heap of `(weight, node, parent)`.
2. Pop the smallest entry. If the node is already in the tree, skip it.
3. Otherwise add the node (and the edge to its parent) to the MST.
4. Push all edges from this node to nodes not yet in the tree.
5. Repeat until the heap is empty.

```
Prim(start):
    heap.push((0, start, -1))
    while heap not empty:
        (w, u, parent) = heap.pop_min()
        if visited[u]: continue
        visited[u] = true
        if parent != -1: add edge (parent, u, w) to MST
        for (v, wt) in neighbors(u):
            if not visited[v]: heap.push((wt, v, u))
```

**Example result (sample graph):** edges `0-2 (3)`, `2-1 (1)`, `1-3 (2)`, `3-4 (2)`, `4-5 (6)`, total weight **14**.

### Complexity
- Time: O(E log V) with a binary heap
- Space: O(V + E)

### Works on
- ✅ Undirected, weighted graphs
- ❌ Directed graphs

### Practical uses
- Designing the cheapest network: cables, pipelines, roads, electrical grids
- Clustering and image segmentation
- Approximation algorithms (for example, the travelling salesman problem)
- Dense graphs, where it usually performs better than Kruskal

### Where it cannot be used
- ❌ **Directed graphs**: the correct structure there is a minimum arborescence (Chu-Liu/Edmonds)
- ❌ **Disconnected graphs** for a single MST: it only spans the start node's component
- ❌ Finding shortest paths: an MST minimises total edge weight, not the distance between two specific nodes

---

## 4. Kruskal's Algorithm

**File:** `kruskal.cpp` | **Data structure:** Sorted edge list + Union-Find (DSU)

### How it works
Kruskal also builds a Minimum Spanning Tree, but it works edge by edge across the whole graph instead of growing from one node.

1. Sort all edges by weight, smallest first.
2. Create a Union-Find structure where every node starts in its own set.
3. For each edge `(u, v)` in sorted order: if `u` and `v` are in different sets, add the edge to the MST and merge the sets. If they are in the same set, skip the edge because it would create a cycle.
4. Stop when V - 1 edges have been chosen.

```
Kruskal():
    sort edges by weight
    for each node: make_set(node)
    for (w, u, v) in edges:
        if find(u) != find(v):
            add (u, v, w) to MST
            union(u, v)
```

**Example result (sample graph):** edges `1-2 (1)`, `1-3 (2)`, `3-4 (2)`, `0-2 (3)`, `4-5 (6)`, total weight **14**. The edges `0-1 (4)` and `2-3 (4)` are skipped because they would form cycles.

### Complexity
- Time: O(E log E), dominated by sorting
- Space: O(V + E)

### Works on
- ✅ Undirected, weighted graphs
- ✅ Disconnected graphs, where it produces a minimum spanning **forest**
- ❌ Directed graphs

### Practical uses
- Network design (same use cases as Prim)
- Sparse graphs, where it usually performs better than Prim
- Clustering: stopping early gives k clusters (single-linkage clustering)
- Circuit design and wiring layout

### Where it cannot be used
- ❌ **Directed graphs**: it relies on undirected edges and cycle detection through sets
- ❌ Shortest path problems
- Not ideal when edges arrive as a stream or are too many to sort in memory

---

## 5. Minimum Spanning Tree (MST)

**File:** `mst.cpp` | **Data structure:** Stack (connectivity check) + DSU

### What it is
An MST is a subset of edges that:
- connects **all** vertices,
- contains **no cycles** (so exactly V - 1 edges), and
- has the **smallest possible total weight**.

Prim and Kruskal are the two classic ways to compute it. `mst.cpp` first checks that the graph is connected using a stack-based DFS, because a disconnected graph has no MST. It then builds the tree with Kruskal and throws an error if the graph is disconnected.

```
MST(graph):
    if graph is not connected: error "no MST exists"
    return Kruskal(graph)
```

### Properties worth knowing
- If all edge weights are distinct, the MST is **unique**. With equal weights there can be several MSTs, but they all have the same total weight.
- **Cut property:** the cheapest edge crossing any cut belongs to some MST.
- **Cycle property:** the heaviest edge on any cycle does not belong to the MST (when it is uniquely heaviest).

### Works on
- ✅ Connected, undirected, weighted graphs
- ❌ Directed graphs (use a minimum spanning arborescence instead)
- ❌ Disconnected graphs (you only get a spanning forest)

### Practical uses
- Laying cable, pipes, or roads at minimum cost
- Telecom and computer network design
- Spanning Tree Protocol (STP) in Ethernet networks to avoid loops
- Approximating the travelling salesman problem
- Cluster analysis and image segmentation

### Where it cannot be used
- ❌ Finding the shortest path between two nodes: the path inside an MST is not necessarily the shortest path in the graph
- ❌ Directed networks such as one-way streets, without a different algorithm
- ❌ Graphs with no weights, where any spanning tree works (BFS or DFS gives one)

---

## 6. Is the graph connected?

**File:** `is_connected.cpp` | **Data structure:** Stack (iterative DFS)

### How it works
Start a DFS from node 0 using a stack and count how many nodes are reached. If the count equals V, the graph is connected.

```
isConnected():
    stack.push(0); visited[0] = true; count = 0
    while stack not empty:
        u = stack.pop(); count++
        for v in neighbors(u):
            if not visited[v]: visited[v] = true; stack.push(v)
    return count == V
```

### Directed graphs have two definitions

| Type | Meaning | How it is checked |
|---|---|---|
| Weakly connected | Connected when arrow directions are ignored | Run the search on an undirected copy |
| Strongly connected | Every node reaches every other node | Search from node 0 in the graph **and** in the reversed graph. Both must reach all nodes |

**Example:** edges `0->1, 1->2, 2->0, 2->3`
- Weakly connected: **yes**
- Strongly connected: **no**, because node 3 has no outgoing edge and cannot reach the others

### Complexity
- Time: O(V + E), Space: O(V)

### Works on
- ✅ Undirected graphs
- ✅ Directed graphs (weak and strong)

### Practical uses
- Verifying a network has no isolated machines
- Checking whether every city or room can be reached
- A pre-check before running Prim or MST
- Validating mazes and game levels (is every area reachable?)

### Where it cannot be used
- ❌ Finding **which** nodes are disconnected or how many groups exist: use the component counter in section 7
- ❌ Finding strongly connected components themselves: use Kosaraju or Tarjan
- A single search from node 0 on an empty graph (V = 0) needs a special case, which the code handles

---

## 7. Is the graph disconnected?

**File:** `is_disconnected.cpp` | **Data structure:** Queue (BFS)

### How it works
A graph is disconnected if it has more than one component. The code loops over all nodes, and each time it finds an unvisited node it starts a BFS, counting one new component.

```
countComponents():
    comps = 0
    for s in 0..V-1:
        if not visited[s]:
            comps++
            BFS from s, marking everything it reaches
    return comps

isDisconnected():  return countComponents() > 1
```

**Example:** V = 5 with edges `0-1` and `2-3` (node 4 isolated) gives 3 components, so the graph is disconnected.

### Complexity
- Time: O(V + E), Space: O(V)

### Works on
- ✅ Undirected graphs
- ✅ Directed graphs (counts **weakly** connected components, ignoring direction)

### Practical uses
- Finding isolated groups in a social network
- Detecting separate islands in a grid or map (flood fill)
- Detecting network partitions after a link failure
- Image processing: counting separate objects

### Where it cannot be used
- ❌ Counting **strongly** connected components in a directed graph: use Kosaraju or Tarjan
- ❌ Finding bridges or articulation points (nodes or edges whose removal disconnects the graph): use a DFS-based low-link algorithm

---

## Choosing the right algorithm

| Problem | Use |
|---|---|
| Fewest edges between two nodes (unweighted) | BFS |
| Cheapest path, non-negative weights | Dijkstra |
| Cheapest path, negative weights allowed | Bellman-Ford |
| Cheapest path between all pairs | Floyd-Warshall |
| Cheapest network connecting everything (dense graph) | Prim |
| Cheapest network connecting everything (sparse graph) | Kruskal |
| Is everything reachable? | `is_connected` |
| How many separate groups? | `is_disconnected` / component count |
| Directed graph, spanning structure | Chu-Liu/Edmonds |

## Additional algorithms worth knowing

These are not implemented in this repository, but they fill the gaps left by the algorithms above.

| Algorithm | Solves | Why it matters here |
|---|---|---|
| DFS | Traversal using a stack or recursion | Basis for cycle detection, topological sort and components |
| Bellman-Ford | Shortest paths with negative weights, detects negative cycles | Fixes Dijkstra's main limitation |
| Floyd-Warshall | All-pairs shortest paths, O(V^3) | Dijkstra and BFS are single-source only |
| A* | Heuristic shortest path | Faster Dijkstra for maps and games |
| Topological sort | Ordering of a directed acyclic graph (DAG) | Task scheduling and build systems |
| Kosaraju / Tarjan | Strongly connected components | Complete strong-connectivity analysis |
| Chu-Liu/Edmonds | Minimum spanning arborescence | The directed-graph counterpart of MST |
| Bridges and articulation points | Critical edges and nodes | Network reliability analysis |

## Common mistakes

1. **Using Dijkstra with negative weights.** The result can be silently wrong.
2. **Forgetting the reverse edge** in an undirected graph. Each edge must be added in both directions.
3. **Running Prim on a disconnected graph** and treating the result as a full MST. It only covers one component.
4. **Mixing up weak and strong connectivity** in directed graphs.
5. **Using `int` for distances** when weights can be large. Use `long long` to avoid overflow, as the code does.
6. **Not skipping stale heap entries** in Dijkstra, which does not break correctness but hurts performance.
7. **Using BFS for weighted shortest paths.** It minimises the number of edges, not the total weight.

## License

Free to use for learning and academic purposes.