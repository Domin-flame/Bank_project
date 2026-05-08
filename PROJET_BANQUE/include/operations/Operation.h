#pragma once

#include <ctime>
#include <string>

#include "../core/Types.h"

class Operation {
private:
    std::time_t date;
    double montant;
    TypeOperation type;
    std::string libelle;

public:
    Operation(double mnt, TypeOperation t, std::string lib);
    void afficher() const;

    std::time_t getDate() const { return date; }
    double getMontant() const { return montant; }
    TypeOperation getType() const { return type; }
    const std::string& getLibelle() const { return libelle; }
};
