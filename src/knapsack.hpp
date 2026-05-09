#ifndef KNAPSACK_HPP
#define KNAPSACK_HPP

#include "parser.hpp"
#include <string>
#include <vector>

struct ItemMochila {
    std::string customerID;
    int peso;
    int valor;
};

struct ResultadoMochila {
    int valorOptimo;
    std::vector<std::string> seleccionados;
};

std::vector<ItemMochila> construirItems(const std::vector<Solicitud>& ordenadas);

ResultadoMochila mochila01(const std::vector<ItemMochila>& items, int W);

#endif