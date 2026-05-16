#ifndef GENERATEUR_RELEVES_H
#define GENERATEUR_RELEVES_H

#include <iostream>
#include <iomanip>
#include <ctime>
#include "core/Compte.h"
#include "systeme/utils.h"

class GenerateurReleves {
public:
    static void afficherReleve(const Compte& cpte) {
        std::cout << "\n============================================" << std::endl;
        std::cout << "RELEVE DE COMPTE N : " << cpte.getNumero() << std::endl;
        std::cout << "Etat du compte : " << etatToString(cpte.getEtat()) << std::endl;
        std::cout << "Solde actuel : " << std::fixed << std::setprecision(2) << cpte.getSolde() << " EUR" << std::endl;
        std::cout << "--------------------------------------------" << std::endl;
        std::cout << std::left << std::setw(20) << "Date" << std::setw(15) << "Libelle" << "Montant" << std::endl;

        for (const auto& op : cpte.getHistorique()) {
            std::time_t t = op->date;
            std::cout << std::left << std::setw(20) << std::ctime(&t) 
                      << std::setw(15) << op->libelle 
                      << op->montant << " EUR" << std::endl;
        }
        std::cout << "============================================\n" << std::endl;
    }
};

#endif
