#include "graph.h"
#include <algorithm>

using namespace std;

const int INF = numeric_limits<int>::min();

Graph::Graph(int vertices) : V(vertices) {
    adjMatrix.resize(V, vector<int>(V, 0));
}

void Graph::addEdge(int u, int v, int weight) {
    adjMatrix[u][v] = weight;
    adjMatrix[v][u] = weight;
}

int Graph::findMaxWeightCycle(int K) {
    vector<int> vertices(V);
    for (int i = 0; i < V; ++i) {
        vertices[i] = i;
    }

    int maxWeight = INF;
    vector<int> bestCycle;

    do {
        vector<int> cycle(vertices.begin(), vertices.begin() + K);

        int weight = 0;
        bool isValidCycle = true;
        for (int i = 0; i < K; ++i) {
            int u = cycle[i];
            int v = cycle[(i + 1) % K];
            if (adjMatrix[u][v] == 0) {
                isValidCycle = false;
                break;
            }
            weight += adjMatrix[u][v];
        }

        if (isValidCycle && weight > maxWeight) {
            maxWeight = weight;
            bestCycle = cycle;
        }
    } while (next_permutation(vertices.begin(), vertices.end()));

    if (maxWeight != INF) {
        cout << "The largest weight cycle " << maxWeight << ": ";
        for (int v : bestCycle) {
            cout << v << " ";
        }
        cout << bestCycle[0] << endl;
    } else {
        cout << "Cycle from " << K << " no vertices were found." << endl;
    }

    return maxWeight;
}