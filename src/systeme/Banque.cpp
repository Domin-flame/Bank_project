#include "../../include/systeme/Banque.h"
#include "../../include/systeme/utils.h"
#include "../../include/systeme/Journalisation.h"
#include "../../include/systeme/Authentification.h"
#include "../../include/services/GenerateurReleves.h"
#include "../../include/services/CalculateurMensuel.h"
#include <iostream>
#include <fstream>

// Simplified user database for demo
static std::map<std::string, std::string> usersDB = {
    {"admin", "admin123"},
    {"client1", "pass123"},
    {"agent", "agent123"}
};

static std::map<std::string, Role> rolesDB = {
    {"admin", Role::ADMIN},
    {"client1", Role::CLIENT},
    {"agent", Role::AGENT}
};
#include <fstream>
#include <sstream>

bool Banque::login(const std::string& login, const std::string& mdp) {
    // Use rolesDB map for consistent role assignment
    sessionAuteur = login;
    
    if (rolesDB.find(login) != rolesDB.end()) {
        Role assignedRole = rolesDB[login];
        currentUser = new User{assignedRole, login};
        Journalisation::logEvenement(sessionAuteur, "Connexion reussie");
        return true;
    }
    
    // Fallback for other users
    if (login == "admin") currentUser = new User{Role::ADMIN, login};
    else if (login.find("agent") == 0) currentUser = new User{Role::AGENT, login};
    else currentUser = new User{Role::CLIENT, login};

    Journalisation::logEvenement(sessionAuteur, "Connexion reussie");
    return true;
}

void Banque::logout() {
    if (currentUser) {
        Journalisation::logEvenement(sessionAuteur, "Deconnexion");
        delete currentUser; // INDISPENSABLE : libere la memoire allouee par 'new User' dans login()
        currentUser = nullptr;
    }
}

User* Banque::getUser() {
    return currentUser;
}

void Banque::afficherTout() {
    std::cout << "Comptes disponibles:\n";
    for (auto& p : comptes) {
        std::cout << " - " << p.first
                  << " | Etat : " << etatToString(p.second->getEtat())
                  << " | Solde : " << p.second->getSolde() << "\n";
    }
}

void Banque::deposer(const std::string& num, double montant, const std::string& lib) {
    if (!comptes.count(num)) { std::cout << "Compte introuvable\n"; return; }
    comptes[num]->deposer(montant, lib, sessionAuteur);
    Journalisation::logEvenement(sessionAuteur, "Depot sur " + num);
}

void Banque::retirer(const std::string& num, double montant, const std::string& lib) {
    if (!comptes.count(num)) { std::cout << "Compte introuvable\n"; return; }
    bool ok = comptes[num]->retirer(montant, lib, sessionAuteur);
    if (ok) Journalisation::logEvenement(sessionAuteur, "Retrait sur " + num);
}

void Banque::genererReleve(const std::string& num) {
    // 1. Verifier si le compte existe
    if (comptes.find(num) == comptes.end()) {
        std::cout << "[ERREUR] Le compte " << num << " n'existe pas." << std::endl;
        return;
    }

    Compte* cpte = comptes[num];

    // 2. Verification des droits d'acces
    bool accesAutorise = false;

    if (currentUser->role == Role::ADMIN || currentUser->role == Role::AGENT) {
        // L'admin et l'agent ont un acces total
        accesAutorise = true;
    } 
    else if (currentUser->role == Role::CLIENT) {
        // Un client ne peut voir que ses propres comptes
        // On compare son login avec le nom du proprietaire du compte
        if (cpte->getProprietaire() == currentUser->login) {
            accesAutorise = true;
        } else {
            std::cout << "[ALERTE SECURITE] Tentative d'acces non autorisee au compte " << num << std::endl;
            Journalisation::logEvenement(currentUser->login, "VIOLATION D'ACCES : Tentative de lecture du compte " + num);
        }
    }

    // 3. Generation ou refus
    if (accesAutorise) {
        GenerateurReleves::afficherReleve(*cpte);
        Journalisation::logEvenement(currentUser->login, "Generation releve : compte " + num);
    }
}

void Banque::traiterMensuel() {
    // Applique interets pour comptes epargne et preleve frais de tenue pour tous
    double fraisTenue = 5.0; // montant fixe mensuel
    for (auto &p : comptes) {
        std::string num = p.first;
        Compte* c = p.second;

        // interets pour comptes epargne
        CompteEpargne* ce = dynamic_cast<CompteEpargne*>(c);
        if (ce) {
            // CalculateurMensuel::traiterInteretsEpargne prend en charge le calcul correct
            CalculateurMensuel::traiterInteretsEpargne(*ce);
            Journalisation::logEvenement("SYSTEME", "Interets appliques sur " + num);
        }

        // Prelevement des frais de tenue
        CalculateurMensuel::appliquerFraisTenue(*c, fraisTenue);
        Journalisation::logEvenement("SYSTEME", "Frais mensuels preleves sur " + num);
    }
    std::cout << "Traitement mensuel execute (interets/frais)." << std::endl;
}

void Banque::virement(const std::string& numSource, const std::string& numDest, double montant) {
    if (!comptes.count(numSource)) { std::cout << "Compte source introuvable\n"; return; }
    if (!comptes.count(numDest)) { std::cout << "Compte destination introuvable\n"; return; }
    if (montant <= 0) { std::cout << "Montant invalide\n"; return; }
    
    Compte* source = comptes[numSource];
    Compte* dest = comptes[numDest];
    
    // Check if source is blocked
    if (source->getEstBloque()) { std::cout << "Compte source bloque\n"; return; }
    if (dest->getEstBloque()) { std::cout << "Compte destination bloque\n"; return; }
    
    // Check if source has sufficient balance
    if (source->getSolde() < montant) { std::cout << "Solde insuffisant\n"; return; }
    
    // Perform transfer
    source->retirer(montant, "VIREMENT_VERS_" + numDest, sessionAuteur);
    dest->deposer(montant, "VIREMENT_DE_" + numSource, sessionAuteur);
    
    Journalisation::logEvenement(sessionAuteur, "Virement " + std::to_string(montant) + " EUR de " + numSource + " vers " + numDest);
    std::cout << "Virement reussi: " << montant << " EUR de " << numSource << " vers " << numDest << "\n";
}

void Banque::annulerOperation(const std::string& num, int indexOp) {
    if (!comptes.count(num)) { std::cout << "Compte introuvable\n"; return; }
    
    auto hist = comptes[num]->getHistorique();
    if (indexOp < 0 || indexOp >= static_cast<int>(hist.size())) {
        std::cout << "Index d'operation invalide.\n";
        return;
    }
    
    auto op = hist[indexOp];
    std::time_t now = std::time(nullptr);
    std::time_t opTime = op->date;
    
    // Check 24-hour rule
    if ((now - opTime) > 86400) {
        std::cout << "Annulation impossible : l'operation date de plus de 24h.\n";
        return;
    }
    
    // Reverse operation
    if (op->type == TypeOperation::DEPOT) {
        comptes[num]->retirer(op->montant, "ANNULATION_" + op->libelle, sessionAuteur);
    } else if (op->type == TypeOperation::RETRAIT) {
        comptes[num]->deposer(op->montant, "ANNULATION_" + op->libelle, sessionAuteur);
    } else {
        std::cout << "Annulation non supportee pour ce type d'operation.\n";
        return;
    }
    
    Journalisation::logEvenement(sessionAuteur, "Annulation operation sur " + num);
    std::cout << "Operation annulee avec succes.\\n";
    
    // Show updated account details
    GenerateurReleves::afficherReleve(*comptes[num]);
}

void Banque::ouvrirCompte(const std::string& proprietaire, int typeCompte, double parametre, double montantInitial) {
    std::string num = "C" + std::to_string(comptes.size() + 1);
    Compte* c = nullptr;
    if (typeCompte == 1) c = new CompteCourant(num, proprietaire, montantInitial, parametre);
    else c = new CompteEpargne(num, proprietaire, montantInitial, parametre);
    comptes[num] = c;
    Journalisation::logEvenement(sessionAuteur, "Ouverture compte " + num);
    std::cout << "Compte cree: " << num << " (" << proprietaire << ")\n";
}

void Banque::validerCompte(const std::string& num) {
    if (!comptes.count(num)) { std::cout << "Compte introuvable\n"; return; }
    comptes[num]->setEtat(EtatCompte::ACTIF);
    Journalisation::logEvenement(sessionAuteur, "Validation compte " + num);
}

void Banque::bloquerCompte(const std::string& num, const std::string& motif) {
    if (comptes.count(num)) {
        comptes[num]->setEtat(EtatCompte::BLOQUE);
        Journalisation::logEvenement(sessionAuteur, "Blocage du compte " + num + " Motif: " + motif);
        std::cout << "Compte " << num << " bloque avec succes." << std::endl;
    }
}

void Banque::debloquerCompte(const std::string& num, const std::string& motif) {
    if (comptes.count(num)) {
        comptes[num]->setEtat(EtatCompte::ACTIF);
        Journalisation::logEvenement(sessionAuteur, "Deblocage du compte " + num + " Motif: " + motif);
        std::cout << "Compte " << num << " debloque avec succes." << std::endl;
    }
}

void Banque::voirJournal() {
    std::ifstream f("banque_audit.log");
    if (!f.is_open()) { std::cout << "Aucun journal trouve\n"; return; }
    std::string line;
    while (std::getline(f, line)) std::cout << line << std::endl;
}

void Banque::afficherMenuPrincipal() {
    int choix;
    do {
        std::cout << "\n--- MENU ADMIN ---" << std::endl;
        std::cout << "1. Afficher tous les comptes\n2. Deposer\n3. Retirer\n4. Releve de compte\n";
        std::cout << "5. Ouvrir un compte\n6. Valider un compte\n7. Bloquer/Debloquer\n";
        std::cout << "8. Historique\n9. Virement\n10. Journalisation (Logs)\n0. Logout\nChoix : ";
        std::cin >> choix;

        switch(choix) {
            case 4: {
                std::string num;
                std::cout << "Numero de compte : "; std::cin >> num;
                if(comptes.count(num)) GenerateurReleves::afficherReleve(*comptes[num]);
                break;
            }
            case 7: {
                std::string num;
                std::cout << "Numero a bloquer : "; std::cin >> num;
                bloquerCompte(num, "administratif");
                break;
            }
            case 10:
                std::cout << "--- Contenu du Journal d'Audit ---" << std::endl;
                voirJournal();
                break;
            case 0:
                logout();
                break;
        }
    } while (choix != 0);
}

// Modifier le constructeur pour avoir des donnees au demarrage
Banque::Banque() {
    // On cree des comptes par defaut pour les tests du jury
    comptes["CC-001"] = new CompteCourant("CC-001", "client1", 1250.0, 300.0);
    comptes["CE-001"] = new CompteEpargne("CE-001", "client1", 5000.0, 2.0);
    comptes["CC-002"] = new CompteCourant("CC-002", "bob", 50.0, 0.0);
}

void Banque::afficherMesComptes() {
    std::cout << "\n--- VOS COMPTES ---" << std::endl;
    for (auto const& [num, cpte] : comptes) {
        if (cpte->getProprietaire() == currentUser->login) {
            std::cout << "- " << num
                      << " | Etat : " << etatToString(cpte->getEtat())
                      << " | Solde : " << cpte->getSolde() << " EUR" << std::endl;
        }
    }
}

void Banque::demanderChequier(const std::string& num) {
    if (comptes.count(num) && comptes[num]->getProprietaire() == currentUser->login) {
        std::cout << "[OK] Demande de chequier enregistree pour le compte " << num << std::endl;
        Journalisation::logEvenement(currentUser->login, "DEMANDE CHEQUIER : " + num);
    } else {
        std::cout << "[ERREUR] Ce compte ne vous appartient pas." << std::endl;
    }
}

void Banque::declarerCartePerdue() {
    std::cout << "[ALERTE] Toutes vos cartes sont desormais bloquees (Opposition)." << std::endl;
    Journalisation::logEvenement(currentUser->login, "OPPOSITION CARTE (PERTE/VOL)");
}