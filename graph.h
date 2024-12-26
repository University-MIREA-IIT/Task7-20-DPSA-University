#ifndef TASK7_20_DPSA_UNIVERSITY_GRAPH_H
#define TASK7_20_DPSA_UNIVERSITY_GRAPH_H

#include <vector>
#include <iostream>
#include <limits>

class Graph {
private:
    int V;
    std::vector<std::vector<int>> adjMatrix;

public:
    Graph(int vertices);

    void addEdge(int u, int v, int weight);

    int findMaxWeightCycle(int K);
};

#endif //TASK7_20_DPSA_UNIVERSITY_GRAPH_H
