#include <bits/stdc++.h>
using namespace std;

class Graph {
    public:
    unordered_map<int, vector<pair<int,int>>> adjList;

    void addEdge(int u, int v, int wt, bool dir) {
        adjList[u].push_back({v, wt});
        if (!dir)
            adjList[v].push_back({u, wt});
    }
    
    void print() {
        for (auto &i : adjList) {
            cout << i.first << " -> ";
            for (auto &j : i.second)
                cout << "(" << j.first << ", " << j.second << ") ";
            cout << endl;
        }
    }

    // Priority-queue-based Dijkstra
    void dijkstra_pq(int src, int n) {
        vector<int> dist(n, INT_MAX);

        // min-heap: (distance, node)
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            pair<int,int> p = pq.top();
            int d = p.first;
            int u = p.second;
            pq.pop();

            // Skip if this is an outdated entry
            if (d != dist[u]) continue;

            for (auto &node : adjList[u]) {
                int v = node.first;
                int wt = node.second;

                if (dist[v] > dist[u] + wt) {
                    dist[v] = dist[u] + wt;
                    pq.push({dist[v], v});
                }
            }
        }

        cout << "\nShortest distances from source " << src << ":\n";
        for (int i = 0; i < n; i++) {
            cout << "Node " << i << ": ";
            if (dist[i] == INT_MAX)
                cout << "Unreachable";
            else
                cout << dist[i];
            cout << endl;
        }
    }
};

int main() {
    cout << "Enter number of nodes and edges: ";
    int n, m;
    cin >> n >> m;

    Graph g;
    cout << "Enter edges (u v wt):\n";
    for (int i = 0; i < m; i++) {
        int u, v, wt;
        cin >> u >> v >> wt;
        g.addEdge(u, v, wt, false); 
    }

    cout << "\nAdjacency List Representation:\n";
    g.print();

    cout << "\nEnter source node for Dijkstra's algorithm: ";
    int src;
    cin >> src;

    g.dijkstra_pq(src, n);

    return 0;
}
