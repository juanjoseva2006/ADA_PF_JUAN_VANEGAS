#ifndef BINARY_SEARCH_HPP
#define BINARY_SEARCH_HPP

#include "parser.hpp"
#include <string>
#include <vector>

std::string busquedaBinaria(const std::vector<Solicitud>& arr,
                            int izq,
                            int der,
                            int k);

#endif