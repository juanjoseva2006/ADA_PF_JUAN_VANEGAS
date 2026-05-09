#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <iomanip>
#include <chrono>

#include "parser.hpp"
#include "mergesort.hpp"
#include "binary_search.hpp"
#include "graph.hpp"
#include "kruskal.hpp"
#include "knapsack.hpp"

// ---------- Helpers de tiempo ----------
using Clock = std::chrono::high_resolution_clock;

double medirOrdenamiento(std::vector<Solicitud> copia) {
    auto inicio = Clock::now();
    mergeSort(copia, 0, (int)copia.size() - 1);
    auto fin = Clock::now();
    return std::chrono::duration<double, std::milli>(fin - inicio).count();
}

// ---------- Main ----------
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: ./ada_pf data/WA_Fn-UseC_-Telco-Customer-Churn.csv\n";
        return 1;
    }
    std::string csvPath = argv[1];

    // ============================================================
    // MODULO A — Divide y Venceras
    // ============================================================
    std::cout << "=== MODULO A: Divide y Venceras ===\n";

    int totalRegistros = 0, nulos = 0;
    std::vector<Solicitud> solicitudes = parsearCSV(csvPath, totalRegistros, nulos);

    std::cout << "Total registros cargados: " << totalRegistros << "\n";
    std::cout << "Registros con TotalCharges nulo: " << nulos << "\n";

    // --- Analisis empirico de tiempos ---
    // Submuestras de 1000, 3500 y todos los registros
    std::vector<int> tamanos = {1000, 3500, totalRegistros};
    std::cout << "\n--- Tiempos de MergeSort ---\n";
    std::cout << std::setw(10) << "n" << std::setw(15) << "Tiempo (ms)" << "\n";
    for (int tam : tamanos) {
        std::vector<Solicitud> sub(solicitudes.begin(), solicitudes.begin() + tam);
        double t = medirOrdenamiento(sub);
        std::cout << std::setw(10) << tam << std::setw(15) << std::fixed << std::setprecision(2) << t << "\n";
    }

    // Ordenar el arreglo completo
    mergeSort(solicitudes, 0, (int)solicitudes.size() - 1);

    // Guardar solicitudes ordenadas
    {
        std::ofstream out("results/solicitudes_ordenadas.csv");
        out << "customerID,tenure,MonthlyCharges,TotalCharges,Churn\n";
        for (const Solicitud& s : solicitudes) {
            out << s.customerID << ","
                << s.tenure << ","
                << std::fixed << std::setprecision(2) << s.monthlyCharges << ","
                << std::fixed << std::setprecision(2) << s.totalCharges << ","
                << (s.churn ? "Yes" : "No") << "\n";
        }
        std::cout << "\nArchivo generado: results/solicitudes_ordenadas.csv\n";
    }

    // --- Busqueda binaria (correccion: tenure exactamente igual a k) ---
    std::vector<int> consultas = {72, 60, 45, 30, 12};
    std::vector<std::string> nombresConsultas = {"Q_A01","Q_A02","Q_A03","Q_A04","Q_A05"};
    std::cout << "\n--- Resultados de busqueda binaria (tenure exacto) ---\n";

    {
        std::ofstream out("results/busquedas_A.txt");
        out << "Busqueda binaria recursiva (tenure exacto)\n";
        out << "==========================================\n";
        for (int i = 0; i < (int)consultas.size(); i++) {
            std::string resultado = busquedaBinaria(solicitudes, 0, (int)solicitudes.size() - 1, consultas[i]);
            std::cout << nombresConsultas[i] << " (k=" << consultas[i] << "): " << resultado << "\n";
            out << nombresConsultas[i] << " (k=" << consultas[i] << "): " << resultado << "\n";
        }
        std::cout << "Archivo generado: results/busquedas_A.txt\n";
    }

    // ============================================================
    // MODULO B — Red de minimo costo (Kruskal)
    // ============================================================
    std::cout << "\n=== MODULO B: Codicioso / Kruskal ===\n";

    // Calcular promedios de MonthlyCharges por grupo (registro i => grupo i mod 20)
    const int N = 20;
    std::vector<double> sumasMC(N, 0.0);
    std::vector<int> conteoGrupo(N, 0);

    // Usar el orden original del dataset (no el ordenado)
    // Re-parsear para tener el orden original
    int tr2 = 0, nu2 = 0;
    std::vector<Solicitud> original = parsearCSV(csvPath, tr2, nu2);
    for (int i = 0; i < (int)original.size(); i++) {
        int grupo = i % N;
        sumasMC[grupo] += original[i].monthlyCharges;
        conteoGrupo[grupo]++;
    }

    std::vector<double> promediosMC(N);
    for (int k = 0; k < N; k++) {
        promediosMC[k] = (conteoGrupo[k] > 0) ? (sumasMC[k] / conteoGrupo[k]) : 0.0;
    }

    Grafo grafo = construirGrafo(promediosMC);

    int nAristas = (int)grafo.aristas.size();
    double sumaPesos = 0.0;
    for (const Arista& a : grafo.aristas) sumaPesos += a.peso;
    double promedioArista = sumaPesos / nAristas;

    std::cout << "Nodos: " << grafo.nNodos << "\n";
    std::cout << "Aristas: " << nAristas << "\n";
    std::cout << "Costo promedio de arista: " << std::fixed << std::setprecision(2) << promedioArista << "\n";

    double pesoMST = 0.0;
    std::vector<Arista> mst = kruskal(grafo, pesoMST);

    std::cout << "Peso total del MST: " << std::fixed << std::setprecision(2) << pesoMST << "\n";

    {
        std::ofstream out("results/mst_red.txt");
        out << "=== MST por Kruskal (Union-Find con union por rango y compresion de caminos) ===\n\n";
        out << "Grafo: " << grafo.nNodos << " nodos, " << nAristas << " aristas\n";
        out << "Costo promedio de arista: " << std::fixed << std::setprecision(2) << promedioArista << "\n\n";
        out << "Aristas del MST (" << mst.size() << " aristas):\n";
        out << std::setw(6) << "u" << std::setw(6) << "v" << std::setw(12) << "peso\n";
        for (const Arista& a : mst) {
            out << std::setw(6) << a.u << std::setw(6) << a.v
                << std::setw(12) << std::fixed << std::setprecision(2) << a.peso << "\n";
        }
        out << "\nPeso total del MST: " << std::fixed << std::setprecision(2) << pesoMST << "\n\n";

        out << "=== Propiedad de eleccion codiciosa (Lema del ciclo) ===\n";
        out << "La primera arista seleccionada por Kruskal fue:\n";
        if (!mst.empty()) {
            out << "  (" << mst[0].u << ", " << mst[0].v << ") con peso " << mst[0].peso << "\n";
            out << "Justificacion: cualquier MST que no incluya esta arista puede modificarse\n";
            out << "incluyendola y eliminando la arista mas pesada del ciclo formado,\n";
            out << "sin aumentar el peso total. Por lo tanto, incluirla no perjudica el optimo.\n";
        }
        std::cout << "Archivo generado: results/mst_red.txt\n";
    }

    // ============================================================
    // MODULO C — Asignacion de ancho de banda (PD Mochila 0-1)
    // ============================================================
    std::cout << "\n=== MODULO C: Programacion Dinamica (Mochila 0-1) ===\n";

    const int W = 500;
    std::vector<ItemMochila> items = construirItems(solicitudes);
    std::cout << "Items seleccionados para la mochila: " << items.size() << "\n";

    ResultadoMochila resultado = mochila01(items, W);

    std::cout << "Valor optimo: " << resultado.valorOptimo << " centavos\n";
    std::cout << "Solicitudes seleccionadas: " << resultado.seleccionados.size() << "\n";

    {
        std::ofstream out("results/asignacion_bw.txt");

        out << "=== Mochila 0-1 por Programacion Dinamica ===\n\n";
        out << "Capacidad W = " << W << "\n";
        out << "Cantidad de items = " << items.size() << "\n";

        out << "\n--- Solucion optima (PD Mochila 0-1) ---\n";
        out << "Valor optimo total: " << resultado.valorOptimo << " centavos\n";
        out << "Numero de solicitudes seleccionadas: " << resultado.seleccionados.size() << "\n";
        out << "CustomerIDs seleccionados:\n";
        for (const std::string& id : resultado.seleccionados) {
            out << "  " << id << "\n";
        }

        out << "\n=== Contraejemplo: fallo del enfoque codicioso ===\n";

        // Tomar exactamente 3 solicitudes
        std::vector<ItemMochila> tres;
        for (int i = 0; i < 3 && i < (int)items.size(); i++) {
            tres.push_back(items[i]);
        }

        // Capacidad reducida
        int W_ce = 0;
        for (const ItemMochila& it : tres) W_ce += it.peso;
        W_ce = (int)(W_ce * 0.6);

        // Codicioso por ratio v/w
        std::vector<ItemMochila> greedy = tres;
        std::sort(greedy.begin(), greedy.end(),
            [](const ItemMochila& a, const ItemMochila& b) {
                double ra = (a.peso > 0) ? (double)a.valor / a.peso : 0.0;
                double rb = (b.peso > 0) ? (double)b.valor / b.peso : 0.0;
                return ra > rb;
            });

        int capacidad = W_ce;
        int valorCodicioso = 0;
        std::string selCodicioso;

        for (const ItemMochila& it : greedy) {
            if (it.peso <= capacidad) {
                capacidad -= it.peso;
                valorCodicioso += it.valor;
                selCodicioso += it.customerID + " ";
            }
        }

        // Resolver exacto con PD para las 3 solicitudes
        ResultadoMochila resCE = mochila01(tres, W_ce);

        std::string selPD;
        for (const std::string& id : resCE.seleccionados) {
            selPD += id + " ";
        }

        out << "Capacidad reducida W' = " << W_ce << "\n";
        out << "Items del contraejemplo:\n";
        out << std::setw(15) << "customerID" << std::setw(8) << "peso"
            << std::setw(8) << "valor" << std::setw(12) << "ratio v/w\n";
        for (const ItemMochila& it : tres) {
            double r = (it.peso > 0) ? (double)it.valor / it.peso : 0.0;
            out << std::setw(15) << it.customerID
                << std::setw(8) << it.peso
                << std::setw(8) << it.valor
                << std::setw(12) << std::fixed << std::setprecision(4) << r << "\n";
        }
        out << "\n";
        out << std::setw(25) << "Enfoque"
            << std::setw(30) << "Solicitudes seleccionadas"
            << std::setw(15) << "Valor total"
            << std::setw(10) << "Optimo?\n";
        out << std::setw(25) << "Codicioso (ratio v/w)"
            << std::setw(30) << selCodicioso
            << std::setw(15) << valorCodicioso
            << std::setw(10) << (valorCodicioso >= resCE.valorOptimo ? "Si" : "No") << "\n";
        out << std::setw(25) << "PD (Mochila 0-1)"
            << std::setw(30) << selPD
            << std::setw(15) << resCE.valorOptimo
            << std::setw(10) << "Si\n";

        out << "\n=== Analisis de complejidad ===\n";
        out << "La mochila 0-1 por tabulacion tiene complejidad Theta(n * W)\n";
        out << "en tiempo (llenar la tabla dp de (n+1) x (W+1))\n";
        out << "y Theta(n * W) en espacio (almacenar la tabla completa).\n";
        out << "n = " << items.size() << ", W = " << W
            << " => operaciones ~= " << items.size() * W << "\n\n";
        out << "Pseudopolinomialidad: el algoritmo es polinomial en n y W,\n";
        out << "pero W puede ser exponencial en el numero de bits que lo representan.\n";
        out << "Por eso se dice pseudopolinomial: es polinomial en el valor numerico\n";
        out << "de W, pero no en el tamano del input (log2(W) bits).\n";

        std::cout << "Archivo generado: results/asignacion_bw.txt\n";
    }

    std::cout << "\n=== Pipeline completado. Archivos en results/ ===\n";
    return 0;
}