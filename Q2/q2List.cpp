
//elichaiza@gmail.com
#include <iostream>
#include <vector>
#include <stack>
#include <list>
#include "q2List.hpp"

using namespace std;




Graph::Graph(int V) {
    this->V = V;
    adj = new list<int>[V];
}

void Graph::addEdge(int v, int w) {
    adj[v].push_back(w);
}

void Graph::DFSUtil(int v, vector<bool> &visited) {
    visited[v] = true;
    cout << v + 1 << " "; // הדפסת הקודקוד, מוסיפים 1 כי הקודקודים מיוצגים מ-1 עד n
    for (int i : adj[v])
        if (!visited[i])
            DFSUtil(i, visited);
}

void Graph::fillOrder(int v, vector<bool> &visited, stack<int> &Stack) {
    visited[v] = true;
    for (int i : adj[v])
        if (!visited[i])
            fillOrder(i, visited, Stack);
    Stack.push(v);
}

Graph Graph::getTranspose() {
    Graph g(V);
    for (int v = 0; v < V; v++) {
        for (int i : adj[v]) {
            g.adj[i].push_back(v);
        }
    }
    return g;
}

void Graph::printSCCs() {
    stack<int> Stack;
    vector<bool> visited(V, false);

    for (int i = 0; i < V; i++)
        if (!visited[i])
            fillOrder(i, visited, Stack);

    Graph gr = getTranspose();
    fill(visited.begin(), visited.end(), false);

    while (!Stack.empty()) {
        int v = Stack.top();
        Stack.pop();

        if (!visited[v]) {
            gr.DFSUtil(v, visited);
            cout << endl;
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    Graph g(n);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u - 1, v - 1); // מקטינים ב-1 כי הקודקודים מיוצגים מ-1 עד n
    }

    cout << "Strongly Connected Components in the given graph:\n";
    g.printSCCs();

    return 0;
}

