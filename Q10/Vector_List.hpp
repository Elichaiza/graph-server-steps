#ifndef VECTOR_LIST_H
#define VECTOR_LIST_H

#include <list>
#include <stack>
#include <vector>

// A directed graph. Vertices are numbered from 1, as in the commands of the client.
class Graph {
    int n;
    std::vector<std::list<int>> adj;

    bool isValid(int v) const;
    void fillOrder(int v, std::vector<bool>& visited, std::stack<int>& order) const;
    void DFSUtil(int v, std::vector<bool>& visited, std::vector<int>& component) const;
    Graph getTranspose() const;

public:
    explicit Graph(int n);
    int size() const;
    bool Newedge(int from, int to);     // false if a vertex does not exist
    bool Removeedge(int from, int to);  // false if there is no such edge
    std::vector<std::vector<int>> Kosaraju() const; // the strongly connected components
};

#endif
