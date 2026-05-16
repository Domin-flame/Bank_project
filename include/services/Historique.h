#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <vector>
#include <algorithm>
#include "../operations/Operation.h"

class Historique {
public:
    // Ajoute une opération à la liste d'un compte
    static void ajouterOperation(std::vector<Operation>& liste, const Operation& op) {
        liste.push_back(op);
    }

    // Permet de retrouver une opération pour l'annulation (Règle des 24h)
    static Operation* trouverOperation(std::vector<Operation>& liste, int index) {
        if (index >= 0 && index < liste.size()) {
            return &liste[index];
        }
        return nullptr;
    }
};

#endif