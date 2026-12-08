// Lab 13 - Task 1 : MST using Prim and Kruskal
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

int n = 5;                          // number of vertices
int e = 7;                          // number of edges
vector< pair<int,int> > adj[10];    // adjacency list  (neighbour, weight)
Edge edges[20];                     // all edges, needed for kruskal
int parent[10];                     // used for cycle checking in kruskal

// ---------- Prim ----------
int primMST(Edge result[]) {
    int key[10];                    // smallest weight to reach each vertex
    int from[10];                   // from which vertex we reached it
    bool done[10];                  // already added in MST or not
    int total = 0;
    int count = 0;

    for (int i = 0; i < n; i++) {
        key[i] = 9999;
        from[i] = -1;
        done[i] = false;
    }
    key[0] = 0;                     // start from vertex 0

    for (int i = 0; i < n; i++) {
        // find the vertex with minimum key which is not done
        int u = -1;
        for (int j = 0; j < n; j++) {
            if (done[j] == false && (u == -1 || key[j] < key[u])) {
                u = j;
            }
        }
        done[u] = true;
        total = total + key[u];

        if (from[u] != -1) {        // vertex 0 has no parent so skip it
            result[count].u = from[u];
            result[count].v = u;
            result[count].w = key[u];
            count++;
        }

        // update the keys of neighbours
        for (int k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].first;
            int w = adj[u][k].second;
            if (done[v] == false && w < key[v]) {
                key[v] = w;
                from[v] = u;
            }
        }
    }
    return total;
}

// ---------- Kruskal ----------
int findParent(int x) {
    while (parent[x] != x) {
        x = parent[x];
    }
    return x;
}

bool compareEdge(Edge a, Edge b) {
    return a.w < b.w;
}

int kruskalMST(Edge result[]) {
    int total = 0;
    int count = 0;

    sort(edges, edges + e, compareEdge);    // sort edges by weight

    for (int i = 0; i < n; i++) {
        parent[i] = i;                      // every vertex is its own set
    }

    for (int i = 0; i < e; i++) {
        int a = findParent(edges[i].u);
        int b = findParent(edges[i].v);
        if (a != b) {                       // different sets so no cycle
            parent[a] = b;
            result[count] = edges[i];
            count++;
            total = total + edges[i].w;
        }
    }
    return total;
}

void addEdge(int index, int u, int v, int w) {
    adj[u].push_back(make_pair(v, w));
    adj[v].push_back(make_pair(u, w));
    edges[index].u = u;
    edges[index].v = v;
    edges[index].w = w;
}

int main() {
    addEdge(0, 0, 1, 2);
    addEdge(1, 0, 3, 6);
    addEdge(2, 1, 2, 3);
    addEdge(3, 1, 3, 8);
    addEdge(4, 1, 4, 5);
    addEdge(5, 2, 4, 7);
    addEdge(6, 3, 4, 9);

    Edge primEdges[10];
    Edge kruskalEdges[10];

    int primCost = primMST(primEdges);
    int kruskalCost = kruskalMST(kruskalEdges);

    cout << "Prim's MST:" << endl;
    for (int i = 0; i < n - 1; i++) {
        cout << primEdges[i].u << " - " << primEdges[i].v
             << "  weight = " << primEdges[i].w << endl;
    }
    cout << "Total cost = " << primCost << endl << endl;

    cout << "Kruskal's MST:" << endl;
    for (int i = 0; i < n - 1; i++) {
        cout << kruskalEdges[i].u << " - " << kruskalEdges[i].v
             << "  weight = " << kruskalEdges[i].w << endl;
    }
    cout << "Total cost = " << kruskalCost << endl << endl;

    // compare costs
    if (primCost == kruskalCost)
        cout << "Cost of both MST is same" << endl;
    else
        cout << "Cost of both MST is different" << endl;

    // compare edges (edge 1-2 and 2-1 are same edge)
    bool same = true;
    for (int i = 0; i < n - 1; i++) {
        bool found = false;
        for (int j = 0; j < n - 1; j++) {
            if ((primEdges[i].u == kruskalEdges[j].u && primEdges[i].v == kruskalEdges[j].v) ||
                (primEdges[i].u == kruskalEdges[j].v && primEdges[i].v == kruskalEdges[j].u)) {
                found = true;
            }
        }
        if (found == false) same = false;
    }

    if (same)
        cout << "Edges of both MST are same" << endl;
    else
        cout << "Edges of both MST are different (cost is still same)" << endl;

    return 0;
}