#include "binary_search.hpp"

// Arreglo ordenado descendentemente (arr[0].tenure >= arr[1].tenure >= ...)
// Buscamos tenure == k exactamente.
std::string busquedaBinaria(const std::vector<Solicitud>& arr, int izq, int der, int k) {
    if (izq > der) {
        return "no encontrado";
    }

    int mid = izq + (der - izq) / 2;

    if (arr[mid].tenure == k) {
        return arr[mid].customerID;
    }

    // Como está en orden descendente:
    // si arr[mid].tenure > k, k podría estar en la mitad derecha
    // si arr[mid].tenure < k, k podría estar en la mitad izquierda
    if (arr[mid].tenure > k) {
        return busquedaBinaria(arr, mid + 1, der, k);
    } else {
        return busquedaBinaria(arr, izq, mid - 1, k);
    }
}