
#ifndef VECTOR_LIST_H
#define VECTOR_LIST_H
#include <iostream>
#include <vector>
#include <list>
#include <stack>
#include <algorithm>
using namespace std;

class Graph {
    int n; // מספר הקודקודים
    vector<list<int>> adj; // רשימת שכנויות

    void fillOrder(int v, vector<bool>& visited, stack<int>& Stack);
    void DFSUtil(int v, vector<bool>& visited, vector<int>& component);

public:
    Graph(int n); // בונה
    Graph Newgraph(int n,int m, int client_fd);
    void Newedge(int i, int j); // הוספת קשת לגרף
    void Removeedge(int i,int j);
    void Kosaraju(); // הדפסת רכיבי הקשירות החזקה
    Graph getTranspose(); // החזרת גרף המהפך
};

#endif //VECTOR_LIST_H
