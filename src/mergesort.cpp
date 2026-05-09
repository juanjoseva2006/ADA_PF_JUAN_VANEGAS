#include "mergesort.hpp"
#include <vector>

static void merge(std::vector<Solicitud>& arr, int izq, int mid, int der) {
    int n1 = mid - izq + 1;
    int n2 = der - mid;

    std::vector<Solicitud> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[izq + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = izq;
    while (i < n1 && j < n2) {
        // Orden descendente por tenure
        if (L[i].tenure >= R[j].tenure) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(std::vector<Solicitud>& arr, int izq, int der) {
    if (izq < der) {
        int mid = izq + (der - izq) / 2;
        mergeSort(arr, izq, mid);
        mergeSort(arr, mid + 1, der);
        merge(arr, izq, mid, der);
    }
}