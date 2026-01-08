#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <chrono>

using namespace std;

struct Edge {
    int source, destination, weight;
};

vector<vector<int>> readFile();
int find(int x, vector<int>& pai);
void union_(int x, int y, vector<int>& pai);
void kruskal(vector<Edge>& arestas_vetor, vector<int>& pai, vector<Edge>& mst);
void dfs(int vertice, vector<vector<pair<int, int>>>& graph, vector<bool>& visitado, vector<int>& caminho);

int main() {
    auto start = chrono::high_resolution_clock::now();

    Edge edge;
    vector<Edge> edges_vector;
    vector<vector<int>> matrix = readFile();
    vector<int> parent(matrix.size()); // Array for vertices
    vector<Edge> mst;
    vector<vector<pair<int, int>>> mstGraph(matrix.size());
    vector<bool> visited(matrix.size(), false);
    vector<int> tspPath;

    // Create vector of structures
    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[i].size(); j++) {
            if (matrix[i][j] != 0) {
                edge.source = i;
                edge.destination = j;
                edge.weight = matrix[i][j];
                edges_vector.push_back(edge);
            }
        }
    }
    
    // Sort edges by weight
    for (int i = 0; i < edges_vector.size(); i++) {
        for (int j = 0; j < edges_vector.size() - i - 1; j++) {
            if (edges_vector[j].weight > edges_vector[j + 1].weight) {
                Edge temp = edges_vector[j];
                edges_vector[j] = edges_vector[j + 1];
                edges_vector[j + 1] = temp;
            }
        }
    }

    // Initialize parent
    for (int i = 0; i < matrix.size(); i++){
        parent[i] = i;
    }

    // Call Kruskal
    kruskal(edges_vector, parent, mst);

    for (int i = 0; i < mst.size(); i++) {
        Edge edge = mst[i];
        mstGraph[edge.source].push_back({edge.destination, edge.weight});
        mstGraph[edge.destination].push_back({edge.source, edge.weight});
    }

    dfs(0, mstGraph, visited, tspPath);

    tspPath.push_back(0);

    // Calculate total cost
    int tspCost = 0;
    for (int i = 0; i < tspPath.size() - 1; i++) {
        int u = tspPath[i];
        int v = tspPath[i + 1];
        tspCost += matrix[u][v];
    }

    // Show final result
    cout << "\n=== TSP SOLUTION ===" << endl;
    cout << "Path: ";
    for (int vertice : tspPath) {
        cout << vertice << " ";
    }

    cout << endl << "Total cost: " << tspCost << endl;

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Execution time: " << duration.count() << " ms" << endl;

    return 0;
}

int find(int x, vector <int>& parent) {
    if (parent[x] == x) {
        return x;
    }
    return find(parent[x], parent);
}

void union_(int x, int y, vector<int>& parent) {
    int rootX = find(x, parent);
    int rootY = find(y, parent);
    if(rootX != rootY) {
        parent[rootY] = rootX;
    }
}

void kruskal(vector<Edge>& edges_vector, vector<int>& parent, vector<Edge>& mst) {    
    for (int i = 0; i < edges_vector.size(); i++) {
        Edge edge = edges_vector[i];
        int rootSource = find(edge.source, parent);
        int rootDestination = find(edge.destination, parent);
        if(rootSource != rootDestination) {
            mst.push_back(edge);
            union_(edge.source, edge.destination, parent);
        }
    }
}

void dfs(int vertex, vector<vector<pair<int, int>>>& graph, vector<bool>& visited, vector<int>& path) {
    visited[vertex] = true;
    path.push_back(vertex);
    
    for (auto& neighbor : graph[vertex]) {
        if (!visited[neighbor.first]) {
            dfs(neighbor.first, graph, visited, path);
        }
    }
}

vector<vector<int>> readFile() {
    ifstream file("input/tsp1_253.txt");
    if (!file.is_open()) {
        cerr << "Not possible to open file\n";
        return {};
    }

    vector<vector<int>> matrix;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        int value;
        vector<int> matrix_line;

        while(ss >> value) {
            matrix_line.push_back(value);
        }
        matrix.push_back(matrix_line);
    }

    file.close();
    cout << "\n\nFile read!\n";

    for (const auto&matrix_line : matrix) {
        for (int value : matrix_line) {
            cout << value << " ";
        }
        cout << endl;
    }

    return matrix;
}