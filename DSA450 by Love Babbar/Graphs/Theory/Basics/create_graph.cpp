#include <iostream>
#include <vector>
using namespace std;

class Graph {
    int V; // No. of vertices
    vector<vector<int>> *adj; // Pointer to an array containing adjacency lists

    public:
        Graph(int V);
        void addEdge(int v, int w);
        void printGraph();
};

Graph::Graph(int V) {
    this->V = V;
    adj = new vector<vector<int>>(V);
}

void Graph::addEdge(int v, int w) {
    (*adj)[v].push_back(w);
    (*adj)[w].push_back(v); // undirected graph
}

void Graph::printGraph() {
    for (int v = 0; v < V; v++) {
        cout << v << ": ";
        for (int w : (*adj)[v])
            cout << w << " ";
        cout << endl;
    }
}

int main() {
    Graph g(5);
    g.addEdge(0, 1);
    g.addEdge(0, 4);
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 3);
    g.addEdge(3, 4);

    g.printGraph();

    return 0;
}
