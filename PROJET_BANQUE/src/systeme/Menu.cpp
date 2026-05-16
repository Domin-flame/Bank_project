#include "../../include/systeme/Menu.h"
#include "../../include/systeme/utils.h"

#include <iostream>

namespace {
void viderEntree() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string etiquetteAccueil(Role role) {
    switch (role) {
        case Role::CLIENT:
            return "Client";
        case Role::AGENT:
            return "Agent";
        case Role::ADMIN:
            return "Administrateur";
        default:
            return "Utilisateur";
    }
}
}

void Menu::executer() {
    Banque banque;
    std::string login;
    std::string motDePasse;

    while (true) {
        if (!banque.getUser()) {
            std::cout << "\n--- CONNEXION BANQUE ---\nLogin: ";
            std::cin >> login;
            std::cout << "Pass : ";
            std::cin >> motDePasse;

            if (!banque.login(login, motDePasse)) {
                std::cout << "Erreur auth.\n";
                continue;
            }
        }

        std::cout << "\nBienvenue " << etiquetteAccueil(banque.getUser()->role)
              << " (" << roleToString(banque.getUser()->role) << ")\n";
        
        // Display base menu options for all users
        std::cout << "1. Voir comptes | 2. Depot | 3. Retrait | 4. Releve | 0. Logout\n";
        
        // Display agent/admin only options
        if (banque.getUser()->role >= Role::AGENT)
            std::cout << "5. Ouvrir | 6. Valider | 7. Bloquer | 8. Debloquer | 9. Journal\n";
        
        std::cout << "Choix: ";

        int choix = 0;
        if (!(std::cin >> choix)) {
            viderEntree();
            continue;
        }

        std::string numeroCompte;
        std::string motif;
        std::string libelle;
        double montant = 0.0;
        double parametre = 0.0;

        switch (choix) {
            case 0:
                banque.logout();
                break;
            case 1:
                banque.afficherTout();
                break;
            case 2:
                std::cout << "Num: ";
                std::cin >> numeroCompte;
                std::cout << "Montant: ";
                std::cin >> montant;
                std::cout << "Libelle: ";
                viderEntree();
                std::getline(std::cin, libelle);
                banque.deposer(numeroCompte, montant, libelle);
                break;
            case 3:
                std::cout << "Num: ";
                std::cin >> numeroCompte;
                std::cout << "Montant: ";
                std::cin >> montant;
                std::cout << "Libelle: ";
                viderEntree();
                std::getline(std::cin, libelle);
                banque.retirer(numeroCompte, montant, libelle);
                break;
            case 4:
                std::cout << "Num: ";
                std::cin >> numeroCompte;
                banque.genererReleve(numeroCompte);
                break;
            case 5:
                if (banque.getUser()->role >= Role::AGENT) {
                    std::cout << "Proprio: ";
                    std::string proprietaireCompte;
                    std::cin >> proprietaireCompte;
                    std::cout << "Type (1:Courant, 2:Epargne): ";
                    int typeCompte = 0;
                    std::cin >> typeCompte;
                    std::cout << "Param (Decouvert/Taux): ";
                    std::cin >> parametre;
                    std::cout << "Initial: ";
                    std::cin >> montant;
                    banque.ouvrirCompte(proprietaireCompte, typeCompte, parametre, montant);
                }
                break;
            case 6:
                if (banque.getUser()->role >= Role::AGENT) {
                    std::cout << "Num: ";
                    std::cin >> numeroCompte;
                    banque.validerCompte(numeroCompte);
                }
                break;
            case 7:
                if (banque.getUser()->role >= Role::AGENT) {
                    std::cout << "Num: ";
                    std::cin >> numeroCompte;
                    std::cout << "Motif: ";
                    viderEntree();
                    std::getline(std::cin, motif);
                    banque.bloquerCompte(numeroCompte, motif);
                }
                break;
            case 8:
                if (banque.getUser()->role >= Role::AGENT) {
                    std::cout << "Num: ";
                    std::cin >> numeroCompte;
                    std::cout << "Motif: ";
                    viderEntree();
                    std::getline(std::cin, motif);
                    banque.debloquerCompte(numeroCompte, motif);
                }
                break;
            case 9:
                if (banque.getUser()->role >= Role::AGENT) {
                    banque.voirJournal();
                }
                break;
            default:
                break;
        }
    }
}
