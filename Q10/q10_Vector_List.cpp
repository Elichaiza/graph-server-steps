// A graph server: one thread per client (proactor), and all the clients share one graph.
// A monitor thread reports when a component starts, or stops, holding at least half of the graph.
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <mutex>
#include <netinet/in.h>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

#include "Vector_List.hpp"
#include "proactor.hpp"

using namespace std;

const int PORT = 9034;
const int MAX_VERTICES = 1000;
const size_t MAX_LINE = 256;

mutex graphMutex; // guards sharedGraph
Graph sharedGraph(0);

pthread_mutex_t majorityMutex = PTHREAD_MUTEX_INITIALIZER; // guards the two flags
pthread_cond_t majorityChanged = PTHREAD_COND_INITIALIZER;
bool hasMajority = false;
bool changed = false;

Graph::Graph(int n) : n(n), adj(n) {}

int Graph::size() const {
    return n;
}

bool Graph::isValid(int v) const {
    return v >= 1 && v <= n;
}

bool Graph::Newedge(int from, int to) {
    if (!isValid(from) || !isValid(to)) return false;
    adj[from - 1].push_back(to - 1);
    return true;
}

bool Graph::Removeedge(int from, int to) {
    if (!isValid(from) || !isValid(to)) return false;
    list<int>& edges = adj[from - 1];
    auto edge = find(edges.begin(), edges.end(), to - 1);
    if (edge == edges.end()) return false;
    edges.erase(edge);
    return true;
}

void Graph::fillOrder(int v, vector<bool>& visited, stack<int>& order) const {
    visited[v] = true;
    for (int next : adj[v]) {
        if (!visited[next]) fillOrder(next, visited, order);
    }
    order.push(v);
}

void Graph::DFSUtil(int v, vector<bool>& visited, vector<int>& component) const {
    visited[v] = true;
    component.push_back(v + 1);
    for (int next : adj[v]) {
        if (!visited[next]) DFSUtil(next, visited, component);
    }
}

Graph Graph::getTranspose() const {
    Graph transpose(n);
    for (int v = 0; v < n; v++) {
        for (int next : adj[v]) transpose.adj[next].push_back(v);
    }
    return transpose;
}

// Kosaraju: order the vertices by when a DFS leaves them, then run a DFS on the reversed graph in that order
vector<vector<int>> Graph::Kosaraju() const {
    stack<int> order;
    vector<bool> visited(n, false);
    for (int v = 0; v < n; v++) {
        if (!visited[v]) fillOrder(v, visited, order);
    }

    Graph transpose = getTranspose();
    fill(visited.begin(), visited.end(), false);
    vector<vector<int>> components;
    while (!order.empty()) {
        int v = order.top();
        order.pop();
        if (visited[v]) continue;
        vector<int> component;
        transpose.DFSUtil(v, visited, component);
        sort(component.begin(), component.end());
        components.push_back(component);
    }
    return components;
}

// Reads one line from a client. Returns false when the client leaves.
bool readLine(int client_fd, string& line) {
    line.clear();
    char c;
    while (recv(client_fd, &c, 1, 0) == 1) {
        if (c == '\n') return true;
        if (c != '\r') line += c;
        if (line.size() > MAX_LINE) return false;
    }
    return false;
}

void reply(int client_fd, const string& text) {
    send(client_fd, text.data(), text.size(), MSG_NOSIGNAL);
}

void updateMajority(const vector<vector<int>>& components, int vertices) {
    bool majority = false;
    for (const auto& component : components) {
        if (component.size() * 2 >= static_cast<size_t>(vertices)) majority = true;
    }
    pthread_mutex_lock(&majorityMutex);
    if (majority != hasMajority) {
        hasMajority = majority;
        changed = true;
        pthread_cond_signal(&majorityChanged);
    }
    pthread_mutex_unlock(&majorityMutex);
}

void* monitorMajority(void*) {
    while (true) {
        pthread_mutex_lock(&majorityMutex);
        while (!changed) pthread_cond_wait(&majorityChanged, &majorityMutex);
        changed = false;
        bool majority = hasMajority;
        pthread_mutex_unlock(&majorityMutex);

        cout << (majority ? "At least 50% of the graph belongs to the same component"
                          : "At least 50% of the graph no longer belongs to the same component") << endl;
    }
}

// The edges are read before the lock is taken, so a slow client does not block the others
bool newGraph(int client_fd, int vertices, int edges) {
    Graph graph(vertices);
    reply(client_fd, "Send " + to_string(edges) + " edges, one in each line\n");
    for (int i = 0; i < edges; i++) {
        string line;
        if (!readLine(client_fd, line)) return false;
        int from, to;
        if (!(istringstream(line) >> from >> to) || !graph.Newedge(from, to)) {
            reply(client_fd, "Invalid edge, try again\n");
            i--;
        }
    }
    lock_guard<mutex> lock(graphMutex);
    sharedGraph = graph;
    reply(client_fd, "Graph created\n");
    return true;
}

// Returns false when the client left in the middle of a command
bool handleCommand(const string& line, int client_fd) {
    istringstream input(line);
    string command;
    int a, b;
    input >> command;

    if (command == "Newgraph" && input >> a >> b && a >= 1 && a <= MAX_VERTICES && b >= 0) {
        return newGraph(client_fd, a, b);
    }
    if (command == "Kosaraju") {
        vector<vector<int>> components;
        int vertices;
        {
            lock_guard<mutex> lock(graphMutex);
            components = sharedGraph.Kosaraju();
            vertices = sharedGraph.size();
        }
        string answer = to_string(components.size()) + " components\n";
        for (const auto& component : components) {
            for (int v : component) answer += to_string(v) + " ";
            answer += "\n";
        }
        reply(client_fd, answer);
        updateMajority(components, vertices);
    } else if (command == "Newedge" && input >> a >> b) {
        lock_guard<mutex> lock(graphMutex);
        reply(client_fd, sharedGraph.Newedge(a, b) ? "Edge added\n" : "Invalid edge\n");
    } else if (command == "Removeedge" && input >> a >> b) {
        lock_guard<mutex> lock(graphMutex);
        reply(client_fd, sharedGraph.Removeedge(a, b) ? "Edge removed\n" : "No such edge\n");
    } else {
        reply(client_fd, "Unknown command, or wrong numbers\n");
    }
    return true;
}

void* serveClient(int client_fd) {
    string line;
    while (readLine(client_fd, line) && handleCommand(line, client_fd)) {
    }
    close(client_fd);
    return nullptr;
}

int main() {
    int listener = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    if (listener < 0 || bind(listener, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0 ||
        listen(listener, 10) < 0) {
        perror("Cannot start the server");
        return 1;
    }

    pthread_t monitor;
    pthread_create(&monitor, nullptr, monitorMajority, nullptr);

    cout << "Waiting for clients on port " << PORT << endl;
    while (true) {
        int client_fd = accept(listener, nullptr, nullptr);
        if (client_fd < 0) continue;
        pthread_t client = startProactor(client_fd, serveClient);
        if (client == 0) {
            close(client_fd);
        } else {
            pthread_detach(client);
        }
    }
}
