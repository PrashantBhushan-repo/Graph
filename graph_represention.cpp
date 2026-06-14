#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
#include <set>
using namespace std;

// ============================================================================
// 1. ADJACENCY LIST (Most Popular - Best for Sparse Graphs)
// ============================================================================
// Space: O(V + E)
// Time to find edge: O(degree of vertex)
// Best for: Most real-world applications, sparse graphs, DFS/BFS

class GraphAdjacencyList {
private:
    unordered_map<int, vector<int>> adjList;
    
public:
    void addEdge(int u, int v, bool isDirected = false) {
        adjList[u].push_back(v);
        if (!isDirected) {
            adjList[v].push_back(u);  // For undirected graphs
        }
    }
    
    // Check if edge exists between u and v
    // Time Complexity: O(degree of u) - must search neighbor list
    bool hasEdge(int u, int v) {
        if (adjList.find(u) == adjList.end()) {
            return false;  // Vertex u doesn't exist
        }
        
        // Search for v in u's neighbor list
        for (int neighbor : adjList[u]) {
            if (neighbor == v) {
                return true;  // Edge found
            }
        }
        return false;  // Edge not found
    }
    
    void display() {
        cout << "\n=== Adjacency List ===\n";
        for (auto& pair : adjList) {
            cout << pair.first << " -> ";
            for (int neighbor : pair.second) {
                cout << neighbor << " ";
            }
            cout << "\n";
        }
    }
};

// ============================================================================
// 2. ADJACENCY MATRIX (Best for Dense Graphs)
// ============================================================================
// Space: O(V²)
// Time to find edge: O(1)
// Best for: Dense graphs, checking if edge exists

class GraphAdjacencyMatrix {
private:
    vector<vector<int>> matrix;
    int vertices;
    
public:
    GraphAdjacencyMatrix(int v) : vertices(v) {
        matrix.assign(v, vector<int>(v, 0));
    }
    
    void addEdge(int u, int v, bool isDirected = false) {
        matrix[u][v] = 1;
        if (!isDirected) {
            matrix[v][u] = 1;  // For undirected graphs
        }
    }
    
    bool hasEdge(int u, int v) {
        return matrix[u][v] == 1;
    }
    
    void display() {
        cout << "\n=== Adjacency Matrix ===\n";
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                cout << matrix[i][j] << " ";
            }
            cout << "\n";
        }
    }
};

// ============================================================================
// 3. EDGE LIST (Best for Edge-Based Operations)
// ============================================================================
// Space: O(E)
// Time to find edge: O(E)
// Best for: Processing all edges, MST algorithms (Kruskal's)

struct Edge {
    int u, v, weight;
};

class GraphEdgeList {
private:
    vector<Edge> edges;
    
public:
    void addEdge(int u, int v, int weight = 1) {
        edges.push_back({u, v, weight});
    }
    
    void display() {
        cout << "\n=== Edge List ===\n";
        for (auto& edge : edges) {
            cout << edge.u << " -- " << edge.v 
                 << " (weight: " << edge.weight << ")\n";
        }
    }
};

// ============================================================================
// 4. WEIGHTED ADJACENCY LIST (For Weighted Graphs - Most Practical)
// ============================================================================

class GraphWeighted {
private:
    unordered_map<int, vector<pair<int, int>>> adjList;  // vertex -> [(neighbor, weight)]
    
public:
    void addEdge(int u, int v, int weight, bool isDirected = false) {
        adjList[u].push_back({v, weight});
        if (!isDirected) {
            adjList[v].push_back({u, weight});
        }
    }
    
    void display() {
        cout << "\n=== Weighted Adjacency List ===\n";
        for (auto& pair : adjList) {
            cout << pair.first << " -> ";
            for (auto& edge : pair.second) {
                cout << "(" << edge.first << ", w:" << edge.second << ") ";
            }
            cout << "\n";
        }
    }
};

// ============================================================================
// COMPARISON AND RECOMMENDATIONS
// ============================================================================
/*
┌─────────────────┬──────────────────┬────────────────┬──────────────────┐
│ Representation  │ Space Complexity │ Edge Lookup    │ Best For         │
├─────────────────┼──────────────────┼────────────────┼──────────────────┤
│ Adjacency List  │ O(V + E)         │ O(deg(V))      │ Sparse graphs    │
│ Adjacency Matrix│ O(V²)            │ O(1)           │ Dense graphs     │
│ Edge List       │ O(E)             │ O(E)           │ Edge operations  │
│ Incidence Matrix│ O(V × E)         │ O(V + E)       │ Specialized      │
└─────────────────┴──────────────────┴────────────────┴──────────────────┘

CHOOSE BASED ON:
1. Graph Density:
   - Sparse (E << V²): Use Adjacency List
   - Dense (E ≈ V²): Use Adjacency Matrix

2. Operations:
   - DFS/BFS traversal: Adjacency List
   - Quick edge check: Adjacency Matrix
   - MST algorithms: Edge List
   - Weighted graphs: Weighted Adjacency List

3. Memory Constraints:
   - Limited memory: Adjacency List or Edge List
   - Frequent queries: Adjacency Matrix

4. Real-world applications:
   - Social networks: Adjacency List (very sparse)
   - Game boards: Adjacency Matrix (dense)
   - Road networks: Weighted Adjacency List
   - Flight routes: Weighted Adjacency List
*/

int main() {
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║         GRAPH REPRESENTATION DEMONSTRATIONS - 5 VERTICES        ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
    
    // Graph structure: 5 vertices (0, 1, 2, 3, 4)
    // Edges: (0-1), (0-2), (1-2), (1-3), (2-3), (3-4), (2-4)
    
    cout << "\nGraph Structure:\n";
    cout << "Vertices: 0, 1, 2, 3, 4\n";
    cout << "Edges: 0-1, 0-2, 1-2, 1-3, 2-3, 3-4, 2-4\n";
    cout << "Type: Undirected Graph\n";
    
    // ========== 1. ADJACENCY LIST ==========
    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
    cout << "│ 1. ADJACENCY LIST - Best for Sparse Graphs                    │\n";
    cout << "│    Space: O(V + E) | Edge Lookup: O(degree)                  │\n";
    cout << "└────────────────────────────────────────────────────────────────┘\n";
    
    GraphAdjacencyList g1;
    g1.addEdge(0, 1, false);
    g1.addEdge(0, 2, false);
    g1.addEdge(1, 2, false);
    g1.addEdge(1, 3, false);
    g1.addEdge(2, 3, false);
    g1.addEdge(2, 4, false);
    g1.addEdge(3, 4, false);
    g1.display();
    
    // Test hasEdge() for Adjacency List
    cout << "\nEdge Lookup Tests (hasEdge function):\n";
    cout << "  Edge 0→1 exists? " << (g1.hasEdge(0, 1) ? "YES ✓" : "NO ✗") << "\n";
    cout << "  Edge 0→3 exists? " << (g1.hasEdge(0, 3) ? "YES ✓" : "NO ✗") << "\n";
    cout << "  Edge 2→4 exists? " << (g1.hasEdge(2, 4) ? "YES ✓" : "NO ✗") << "\n";
    cout << "  Edge 1→4 exists? " << (g1.hasEdge(1, 4) ? "YES ✓" : "NO ✗") << "\n";
    
    // ========== 2. ADJACENCY MATRIX ==========
    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
    cout << "│ 2. ADJACENCY MATRIX - Best for Dense Graphs                   │\n";
    cout << "│    Space: O(V²) | Edge Lookup: O(1)                          │\n";
    cout << "│    (Rows and Columns: 0, 1, 2, 3, 4)                         │\n";
    cout << "└────────────────────────────────────────────────────────────────┘\n";
    
    GraphAdjacencyMatrix g2(5);
    g2.addEdge(0, 1, false);
    g2.addEdge(0, 2, false);
    g2.addEdge(1, 2, false);
    g2.addEdge(1, 3, false);
    g2.addEdge(2, 3, false);
    g2.addEdge(2, 4, false);
    g2.addEdge(3, 4, false);
    g2.display();
    
    // Test hasEdge() for Adjacency Matrix
    cout << "\nEdge Lookup Tests (hasEdge function):\n";
    cout << "  Edge 0→1 exists? " << (g2.hasEdge(0, 1) ? "YES ✓" : "NO ✗") << "\n";
    cout << "  Edge 0→3 exists? " << (g2.hasEdge(0, 3) ? "YES ✓" : "NO ✗") << "\n";
    cout << "  Edge 2→4 exists? " << (g2.hasEdge(2, 4) ? "YES ✓" : "NO ✗") << "\n";
    cout << "  Edge 1→4 exists? " << (g2.hasEdge(1, 4) ? "YES ✓" : "NO ✗") << "\n";
    
    // ========== 3. EDGE LIST ==========
    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
    cout << "│ 3. EDGE LIST - Best for Edge-based Operations                │\n";
    cout << "│    Space: O(E) | Edge Lookup: O(E)                           │\n";
    cout << "└────────────────────────────────────────────────────────────────┘\n";
    
    GraphEdgeList g3;
    g3.addEdge(0, 1, 10);
    g3.addEdge(0, 2, 20);
    g3.addEdge(1, 2, 15);
    g3.addEdge(1, 3, 25);
    g3.addEdge(2, 3, 30);
    g3.addEdge(2, 4, 35);
    g3.addEdge(3, 4, 40);
    g3.display();
    
    // ========== 4. WEIGHTED ADJACENCY LIST ==========
    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
    cout << "│ 4. WEIGHTED ADJACENCY LIST - Best for Real-world Apps        │\n";
    cout << "│    Space: O(V + E) | Edge Lookup: O(degree)                  │\n";
    cout << "│    Format: vertex -> (neighbor, weight)                      │\n";
    cout << "└────────────────────────────────────────────────────────────────┘\n";
    
    GraphWeighted g4;
    g4.addEdge(0, 1, 10, false);
    g4.addEdge(0, 2, 20, false);
    g4.addEdge(1, 2, 15, false);
    g4.addEdge(1, 3, 25, false);
    g4.addEdge(2, 3, 30, false);
    g4.addEdge(2, 4, 35, false);
    g4.addEdge(3, 4, 40, false);
    g4.display();
    
    // ========== SUMMARY ==========
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║                        SUMMARY & STATS                         ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
    cout << "\nGraph Information:\n";
    cout << "  • Total Vertices (V): 5\n";
    cout << "  • Total Edges (E): 7\n";
    cout << "  • Graph Density: E/(V×(V-1)/2) = 7/10 = 70% (Dense)\n";
    cout << "\nMemory Comparison:\n";
    cout << "  • Adjacency List:       ~" << (5 + 2*7) << " units\n";
    cout << "  • Adjacency Matrix:     ~" << (5*5) << " units  (25 cells)\n";
    cout << "  • Edge List:            ~" << (3*7) << " units  (7 edges × 3 fields)\n";
    cout << "  • Weighted Adj List:    ~" << (5 + 2*2*7) << " units (edges with weights)\n";
    
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║                      ALGO COMPLEXITY                           ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
    cout << "\nOperation Complexities:\n";
    cout << "  DFS/BFS:          O(V + E)        O(V²)         O(V + E)\n";
    cout << "  Add Edge:         O(1)            O(1)          O(1)\n";
    cout << "  Remove Edge:      O(degree)       O(1)          O(E)\n";
    cout << "  Check Edge:       O(degree)       O(1)          O(E)\n";
    cout << "  Find All Edges:   O(V + E)        O(V²)         O(E)  ✓ BEST\n\n";
    
    return 0;
}
