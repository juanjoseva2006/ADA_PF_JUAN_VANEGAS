#include "parser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

// Divide una línea CSV respetando que no hay campos con comas dentro de comillas
// (el dataset Telco no los tiene, así que podemos hacer split simple)
static std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> campos;
    std::string campo;
    bool enComillas = false;
    for (char c : line) {
        if (c == '"') {
            enComillas = !enComillas;
        } else if (c == ',' && !enComillas) {
            campos.push_back(campo);
            campo.clear();
        } else {
            campo += c;
        }
    }
    campos.push_back(campo);
    return campos;
}

std::vector<Solicitud> parsearCSV(const std::string& filepath,
                                   int& totalRegistros,
                                   int& nulos) {
    std::vector<Solicitud> solicitudes;
    totalRegistros = 0;
    nulos = 0;

    std::ifstream archivo(filepath);
    if (!archivo.is_open()) {
        std::cerr << "Error: no se pudo abrir " << filepath << std::endl;
        return solicitudes;
    }

    std::string linea;
    // Ignorar cabecera
    std::getline(archivo, linea);

    // Índices de columnas en el CSV Telco:
    // 0:customerID, 1:gender, 2:SeniorCitizen, 3:Partner, 4:Dependents,
    // 5:tenure, 6:PhoneService, 7:MultipleLines, 8:InternetService,
    // 9:OnlineSecurity, 10:OnlineBackup, 11:DeviceProtection,
    // 12:TechSupport, 13:StreamingTV, 14:StreamingMovies, 15:Contract,
    // 16:PaperlessBilling, 17:PaymentMethod, 18:MonthlyCharges,
    // 19:TotalCharges, 20:Churn

    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;
        std::vector<std::string> campos = splitCSV(linea);
        if ((int)campos.size() < 21) continue;

        Solicitud s;
        s.customerID = campos[0];

        // tenure
        s.tenure = std::stoi(campos[5]);

        // MonthlyCharges
        s.monthlyCharges = std::stod(campos[18]);

        // TotalCharges: puede ser espacio en blanco si tenure == 0
        std::string tc = campos[19];
        // Quitar espacios
        std::string tc_trim;
        for (char c : tc) {
            if (c != ' ') tc_trim += c;
        }
        if (tc_trim.empty()) {
            s.totalCharges = 0.0;
            nulos++;
        } else {
            s.totalCharges = std::stod(tc_trim);
        }

        // Churn
        s.churn = (campos[20] == "Yes");

        solicitudes.push_back(s);
        totalRegistros++;
    }

    archivo.close();
    return solicitudes;
}