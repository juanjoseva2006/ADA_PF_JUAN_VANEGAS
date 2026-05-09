#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>

struct Arista {
    int u, v;
    double peso;
};

struct Grafo {
    int nNodos;
    std::vector<Arista> aristas;
};

class UnionFind {
private:
    std::vector<int> padre;
    std::vector<int> rango;

public:
    UnionFind(int n);

    int find(int x);

    bool unite(int x, int y);
};

Grafo construirGrafo(const std::vector<double>& promediosMC);

#endif