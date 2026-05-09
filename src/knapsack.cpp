#include "knapsack.hpp"
#include <cmath>
#include <vector>

std::vector<ItemMochila> construirItems(const std::vector<Solicitud>& ordenadas) {
    std::vector<ItemMochila> items;
    int count = 0;
    for (const Solicitud& s : ordenadas) {
        if (!s.churn) { // Churn = No => solicitud activa
            ItemMochila item;
            item.customerID = s.customerID;
            item.peso  = (int)std::round(s.totalCharges / 10.0);
            item.valor = (int)std::round(s.monthlyCharges * 10.0);
            items.push_back(item);
            count++;
            if (count == 50) break;
        }
    }
    return items;
}

ResultadoMochila mochila01(const std::vector<ItemMochila>& items, int W) {
    int n = (int)items.size();

    // Tabla dp[i][w] = maximo valor usando los primeros i items con capacidad w
    // Dimensiones: (n+1) x (W+1)
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        int w_i = items[i - 1].peso;
        int v_i = items[i - 1].valor;
        for (int w = 0; w <= W; w++) {
            // No incluir item i
            dp[i][w] = dp[i - 1][w];
            // Incluir item i (si cabe)
            if (w_i <= w) {
                int conItem = dp[i - 1][w - w_i] + v_i;
                if (conItem > dp[i][w]) {
                    dp[i][w] = conItem;
                }
            }
        }
    }

    // Backtracking para recuperar los items seleccionados
    ResultadoMochila res;
    res.valorOptimo = dp[n][W];

    int w = W;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            // Item i fue incluido
            res.seleccionados.push_back(items[i - 1].customerID);
            w -= items[i - 1].peso;
        }
    }

    return res;
}