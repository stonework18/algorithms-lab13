#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
#include <queue>
#include <utility>
#include <map>
#include <set>
using namespace std;
class PrimMST {
private:
	int V;
	vector<vector<int>> adj; 

public:
	PrimMST(int vertices) : V(vertices) {
		adj.resize(V, vector<int>(V, 0));
	}

	void addEdge(int u, int v, int weight) {
		adj[u][v] = weight;
		adj[v][u] = weight;
	}
    int primMST() { 
        vector<int> minEdge(V, INT_MAX); 
        vector<bool> inMST(V, false); 
        vector<int> parent(V, -1); 
        int totalWeight = 0;

        using pii = pair<int, int>;  
        priority_queue<pii, vector<pii>, greater<pii>> pq;

        minEdge[0] = 0;
        pq.push({ 0, 0 });

        while (!pq.empty()) {
            int w = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (inMST[u]) continue; 

            inMST[u] = true;
            totalWeight += w;

            for (int v = 0; v < V; v++) {
                if (adj[u][v] != 0 && !inMST[v] && adj[u][v] < minEdge[v]) {
                    minEdge[v] = adj[u][v]; 
                    parent[v] = u; 
                    pq.push({ minEdge[v], v });
                }
            }
        }
        cout << "Edges of the minimum spanning tree:" << endl;
        for (int i = 1; i < V; i++) {
            if (parent[i] != -1) {
                cout << " " << parent[i] << " - " << i << " (weight: " << minEdge[i] <<
                    ")" << endl;
            }
        }
        return totalWeight;
    }

};

class DSU {
private:
    vector<int> parent;
    vector<int> rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); 
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY) return;
        if (rank[rootX] < rank[rootY]) parent[rootX] = rootY;
        else if (rank[rootX] > rank[rootY]) parent[rootY] = rootX;
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }

    bool connected(int x, int y) {
        return find(x) == find(y);
    }
};
struct Edge {
    int u, v, weight;
    Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
};
class KruskalMST {
private:
    int V;
    vector<Edge> edges;

public:
    KruskalMST(int vertices) : V(vertices) {} 
    void addEdge(int u, int v, int weight) { edges.push_back(Edge(u, v, weight)); } 

    int kruskalMST() {
        sort(edges.begin(), edges.end(),
            [](const Edge& a, const Edge& b) {
                return a.weight < b.weight;
            });

        DSU dsu(V);
        int totalWeight = 0;
        int edgesUsed = 0;

        cout << "\nRoads that need to be built (Kruskal’s algorithm):" << endl;
        for (const Edge& e : edges) {
            if (!dsu.connected(e.u, e.v)) { 
                dsu.unite(e.u, e.v); 
                totalWeight += e.weight;
                edgesUsed++;
                cout << " Cities " << e.u << " -  Cities " << e.v << " (cost: " << e.weight << ")"
                    << endl;

                if (edgesUsed == V - 1) break;
            }
        }
        if (edgesUsed != V - 1) {
            cout << "\nThe graph is not connected.!" << endl;
            map<int, vector<int>> components;
            for (int i = 0; i < V; i++) {
                components[dsu.find(i)].push_back(i);
            }
            int compCount = 1;
            for (auto const& [root, cities] : components) {
                cout << " Component " << compCount++ << ": ";
                for (int city : cities) {
                    cout << "Cities " << city << ", ";
                }
                cout << endl;
            }
            return -1;
        }

        return totalWeight;
    }
};

int main() {
    PrimMST g(5);
    g.addEdge(0, 1, 2);
    g.addEdge(0, 3, 6);
    g.addEdge(1, 2, 3);
    g.addEdge(1, 3, 8);
    g.addEdge(1, 4, 5);
    g.addEdge(2, 4, 7);
    g.addEdge(3, 4, 9);

    int weight = g.primMST();
    cout << "Total weight MST: " << weight << endl;

    KruskalMST g1(5);
    g1.addEdge(0, 1, 2); 
    g1.addEdge(0, 3, 6); 
    g1.addEdge(1, 2, 3);
    g1.addEdge(1, 3, 8); 
    g1.addEdge(1, 4, 5); 
    g1.addEdge(2, 4, 7);
    g1.addEdge(3, 4, 9);

    int weight1 = g1.kruskalMST();
    if (weight1 != -1) {
        cout << "The total minimum cost of the connection: " << weight1 << endl;
    }

    KruskalMST g2(6);
    g2.addEdge(0, 1, 10);
    g2.addEdge(1, 2, 15);
    g2.addEdge(3, 4, 20);
    g2.addEdge(4, 5, 25);

    int weight2 = g2.kruskalMST();
    if (weight2 == -1) {
        cout << "MST has not been built." << endl;
    }
    return 0;
}
