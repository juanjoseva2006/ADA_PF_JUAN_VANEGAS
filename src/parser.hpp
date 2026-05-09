#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <vector>

struct Solicitud {
    std::string customerID;
    int tenure;
    double monthlyCharges;
    double totalCharges;
    bool churn; // true = Yes, false = No
};

std::vector<Solicitud> parsearCSV(const std::string& filepath,
                                  int& totalRegistros,
                                  int& nulos);

#endif