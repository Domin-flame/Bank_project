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
    bool continuerSession = true;

    while (continuerSession) {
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
        if (banque.getUser()->role >= Role::AGENT) {
            std::cout << "5. Ouvrir | 6. Valider | 7. Bloquer | 8. Debloquer\n";
            std::cout << "9. Virement | 10. Annuler | 11. Journal | 12. Traitement mensuel\n";
        }
        
        std::cout << "Choix: ";

        int topChoix = 0;
        if (!(std::cin >> topChoix)) {
            viderEntree();
            continuerSession = false;
            break;
        }

        std::string numeroCompte;
        std::string motif;
        std::string libelle;
        double montant = 0.0;
        double parametre = 0.0;

        switch (topChoix) {
            case 0:
                banque.logout();
                continuerSession = false;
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
                    std::string numSource, numDest;
                    std::cout << "Compte source: ";
                    std::cin >> numSource;
                    std::cout << "Compte destination: ";
                    std::cin >> numDest;
                    std::cout << "Montant: ";
                    std::cin >> montant;
                    banque.virement(numSource, numDest, montant);
                }
                break;
            case 10:
                if (banque.getUser()->role >= Role::AGENT) {
                    std::cout << "Num compte: ";
                    std::cin >> numeroCompte;
                    std::cout << "Index operation (0-based): ";
                    int indexOp = 0;
                    std::cin >> indexOp;
                    banque.annulerOperation(numeroCompte, indexOp);
                }
                break;
            case 12:
                if (banque.getUser()->role >= Role::AGENT) {
                    banque.traiterMensuel();
                }
                break;
            case 11:
                if (banque.getUser()->role >= Role::AGENT) {
                    banque.voirJournal();
                }
                break;
            default:
                break;
        }
        
        Role userRole = banque.getUser()->role;
        int choix;
        std::string num;

        if (userRole == Role::CLIENT) {
            std::cout << "\n--- ESPACE CLIENT ---" << std::endl;
            std::cout << "1. Voir mes comptes et soldes" << std::endl;
            std::cout << "2. Generer un releve" << std::endl;
            std::cout << "3. Demander un chequier" << std::endl;
            std::cout << "4. Declarer carte perdue (URGENCE)" << std::endl;
            std::cout << "0. Deconnexion" << std::endl;
        } else {
            std::cout << "\n--- ESPACE GESTION (Agent/Admin) ---" << std::endl;
            std::cout << "1. Liste de tous les comptes" << std::endl;
            std::cout << "2. Ouvrir un compte" << std::endl;
            std::cout << "3. Bloquer/Debloquer un compte" << std::endl;
            std::cout << "4. Voir le journal d'audit (Logs)" << std::endl;
            std::cout << "0. Deconnexion" << std::endl;
        }

        std::cout << "Choix : ";
        std::cin >> choix;

        if (userRole == Role::CLIENT) {
            switch(choix) {
                case 1: banque.afficherMesComptes(); break;
                case 2: 
                    std::cout << "Numero de compte : "; std::cin >> num;
                    banque.genererReleve(num); // La securite ajoutee avant fera le job !
                    break;
                case 3:
                    std::cout << "Pour quel compte ? "; std::cin >> num;
                    banque.demanderChequier(num);
                    break;
                case 4: banque.declarerCartePerdue(); break;
                case 0: banque.logout(); continuerSession = false; break;
            }
        } else {
            // ... Switch case pour l'Admin/Agent (ouvrirCompte, voirJournal, etc.) ...
        }
    }
}

