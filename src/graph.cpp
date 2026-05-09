#include "graph.hpp"
#include <cmath>

UnionFind::UnionFind(int n) {
    padre.resize(n);
    rango.resize(n, 0);
    for (int i = 0; i < n; i++) padre[i] = i;
}

int UnionFind::find(int x) {
    // Compresion de caminos
    if (padre[x] != x) {
        padre[x] = find(padre[x]);
    }
    return padre[x];
}

bool UnionFind::unite(int x, int y) {
    int px = find(x);
    int py = find(y);
    if (px == py) return false;

    // Union por rango
    if (rango[px] < rango[py]) {
        padre[px] = py;
    } else if (rango[px] > rango[py]) {
        padre[py] = px;
    } else {
        padre[py] = px;
        rango[px]++;
    }
    return true;
}

Grafo construirGrafo(const std::vector<double>& promediosMC) {
    int N = (int)promediosMC.size(); // 20
    Grafo g;
    g.nNodos = N;

    // c(u,v) = floor(round(Mu, 2) + round(Mv, 2))
    for (int u = 0; u < N; u++) {
        for (int v = u + 1; v < N; v++) {
            // Redondear a 2 decimales
            double mu = std::round(promediosMC[u] * 100.0) / 100.0;
            double mv = std::round(promediosMC[v] * 100.0) / 100.0;
            double peso = std::floor(mu + mv);
            g.aristas.push_back({u, v, peso});
        }
    }

    return g;
}