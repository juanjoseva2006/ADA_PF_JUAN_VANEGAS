#include "kruskal.hpp"
#include <algorithm>

std::vector<Arista> kruskal(Grafo& g, double& pesoTotal) {
    // Ordenar aristas por peso ascendente
    std::vector<Arista> aristas = g.aristas;
    std::sort(aristas.begin(), aristas.end(), [](const Arista& a, const Arista& b) {
        return a.peso < b.peso;
    });

    UnionFind uf(g.nNodos);
    std::vector<Arista> mst;
    pesoTotal = 0.0;

    for (const Arista& a : aristas) {
        if (uf.unite(a.u, a.v)) {
            mst.push_back(a);
            pesoTotal += a.peso;
            // El MST de un grafo con N nodos tiene exactamente N-1 aristas
            if ((int)mst.size() == g.nNodos - 1) break;
        }
    }

    return mst;
}