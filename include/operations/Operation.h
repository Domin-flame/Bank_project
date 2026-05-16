#ifndef OPERATION_H
#define OPERATION_H
#include <ctime>
#include <string>
#include "../core/Types.h"
#include <iostream>

class Operation {
public:
    std::time_t date;
    double montant;
    TypeOperation type;
    std::string libelle;
    std::string auteur;

    Operation(double mnt, TypeOperation t, std::string lib, std::string aut = "");
    void afficher() const;
};

#endif