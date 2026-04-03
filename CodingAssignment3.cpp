// Coding Assignment 3 - C++ Template

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <fstream>

using namespace std;

// Step 1: Check whether the graph has an Euler circuit
bool has_euler_circuit(int n, const vector<pair<int, int>>& edges) {

    // Compute the degree of each vertex
    vector<int> degree(n, 0);

    for (auto e : edges) {
        int u = e.first;
        int v = e.second;

        degree[u]++;
        degree[v]++;
    }

    // A connected graph has an Euler circuit
    // iff every vertex has even degree

    for (int i = 0; i < n; i++) {

        if (degree[i] % 2 != 0) {
            return false;
        }

    }

    return true;
}


// Step 2: Construct an Euler circuit
vector<int> find_euler_circuit(int n, const vector<pair<int, int>>& edges) {

    if (!has_euler_circuit(n, edges)) {
        return {};
    }

    int m = edges.size();

    // adjacency list: (neighbor, edge_id)
    vector<vector<pair<int,int>>> adj(n);

    for (int i = 0; i < m; i++) {

        int u = edges[i].first;
        int v = edges[i].second;

        adj[u].push_back({v, i});
        adj[v].push_back({u, i});

    }

    vector<bool> used(m, false);

    vector<int> circuit;

    stack<int> st;

    // start from any vertex that has edges
    int start = edges[0].first;

    st.push(start);

    // Hierholzer's Algorithm
    while (!st.empty()) {

        int u = st.top();

        while (!adj[u].empty() && used[adj[u].back().second]) {
            adj[u].pop_back();
        }

        if (adj[u].empty()) {
            circuit.push_back(u);
            st.pop();
        }

        else {
            pair<int, int> edge = adj[u].back();
            adj[u].pop_back();

            int v = edge.first;
            int edge_id = edge.second;

            if (!used[edge_id]) {
                used[edge_id] = true;
                st.push(v);
            }
        }

    }

    reverse(circuit.begin(), circuit.end());

    return circuit;
}


// Helper function to print the circuit
void print_circuit(const vector<int>& circuit) {

    cout << "[";

    for (int i = 0; i < circuit.size(); i++) {

        cout << circuit[i];

        if (i + 1 < circuit.size()) {
            cout << ", ";
        }

    }

    cout << "]";
}


int main() {

    ifstream fin("input.txt");

    if (!fin) {
        cerr << "Error: could not open input.txt" << endl;
        return 1;
    }

    int n, m;

    fin >> n >> m;

    vector<pair<int,int>> edges;

    for (int i = 0; i < m; i++) {

        int a, b;

        fin >> a >> b;

        edges.push_back({a, b});

    }

    fin.close();

    bool exists = has_euler_circuit(n, edges);

    cout << "Euler Circuit Exists = "
         << (exists ? "True" : "False") << endl;

    if (!exists) {

        cout << "Euler Circuit = None" << endl;

    }

    else {

        vector<int> circuit = find_euler_circuit(n, edges);

        cout << "Euler Circuit = ";

        print_circuit(circuit);

        cout << endl;

    }

    return 0;
}
