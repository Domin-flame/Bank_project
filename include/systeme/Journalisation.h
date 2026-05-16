#ifndef JOURNALISATION_H
#define JOURNALISATION_H

#include <iostream>
#include <fstream>
#include <string>
#include "utils.h"

class Journalisation {
public:
    static void logEvenement(const std::string& auteur, const std::string& action) {
        std::ofstream fichierLog("banque_audit.log", std::ios::app);
        std::string entree = "[" + horodatage() + "] Utilisateur: " + auteur + " | Action: " + action;
        
        if (fichierLog.is_open()) {
            fichierLog << entree << std::endl;
        }
        // Affichage console pour le debug
        std::cout << "[LOG] " << entree << std::endl;
    }
};

#endif