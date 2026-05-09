# ADA_PF — Práctica Final Integradora

**Análisis de Algoritmos — Universidad EAFIT 2026/01**

## Descripción

Pipeline en C++ que resuelve tres subproblemas sobre el dataset Telecom Customer Churn:

- **Módulo A**: Ordenamiento por MergeSort + búsqueda binaria recursiva (Divide y Vencerás)
- **Módulo B**: MST por Kruskal con Union-Find (Algoritmo Codicioso)
- **Módulo C**: Asignación de ancho de banda por Mochila 0-1 con tabulación (Programación Dinámica)

## Estructura del repositorio

```
ADA_PF/
├── README.md
├── data/
│   └── WA_Fn-UseC_-Telco-Customer-Churn.csv
├── results/
│   ├── solicitudes_ordenadas.csv
│   ├── busquedas_A.txt
│   ├── mst_red.txt
│   └── asignacion_bw.txt
├── src/
│   ├── main.cpp
│   ├── parser.cpp / parser.hpp
│   ├── mergesort.cpp / mergesort.hpp
│   ├── binary_search.cpp / binary_search.hpp
│   ├── graph.cpp / graph.hpp
│   ├── kruskal.cpp / kruskal.hpp
│   └── knapsack.cpp / knapsack.hpp
└── report/
    └── Informe.pdf
```

## Compilación y ejecución

```bash
g++ -std=c++17 -O2 -o ada_pf src/main.cpp src/*.cpp
./ada_pf data/WA_Fn-UseC_-Telco-Customer-Churn.csv
```

Todos los archivos de `results/` se generan en una sola ejecución.

## Requisitos

- g++ con soporte C++17
- El archivo CSV debe estar en `data/`

## Notas sobre la búsqueda binaria (corrección del profesor)

La función busca un registro con `tenure` **exactamente igual** a `k`.  
Si existen varios con el mismo valor, retorna cualquiera de ellos.  
Si no existe ninguno, retorna `"no encontrado"`.

## Valores de referencia (Módulo A)

| Propiedad | Valor |
|---|---|
| Total registros cargados | 7,043 |
| Registros TotalCharges nulo | 11 |
| Registros Churn = No | 5,174 |
| tenure máximo | 72 |
| tenure mínimo | 0 |
