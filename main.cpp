#include "graph.h"

int main() {
    int V = 5;
    int K = 4;
    Graph g(V);

    g.addEdge(0, 1, 1);
    g.addEdge(0, 2, 2);
    g.addEdge(0, 4, 10);
    g.addEdge(1, 4, 6);
    g.addEdge(1, 3, 3);
    g.addEdge(2, 4, 7);
    g.addEdge(2, 3, 4);
    g.addEdge(3, 4, 11);

    g.findMaxWeightCycle(K);

    return 0;
}
