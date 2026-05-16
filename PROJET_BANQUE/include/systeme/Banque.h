#pragma once

#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "../core/Types.h"
#include "../core/Compte.h"
#include "../core/CompteCourant.h"
#include "../core/CompteEpargne.h"

struct Utilisateur {
    std::string login;
    std::string mdp;
    std::string nom;
    Role role;
};

class JournalTrace {
    std::vector<std::string> entrees;

    static std::string formatterDate(std::time_t value) {
        std::tm* localTime = std::localtime(&value);
        std::ostringstream stream;
        stream << std::put_time(localTime, "%Y-%m-%d %H:%M:%S");
        return stream.str();
    }

public:
    bool estVide() const {
        return entrees.empty();
    }

    void enregistrer(const std::string& login, Role role, const std::string& action,
                     const std::string& cible, const std::string& motif = "") {
        std::ostringstream stream;
        stream << "[" << formatterDate(std::time(nullptr)) << "] "
               << login << " (" << static_cast<int>(role) << ") "
               << action << " " << cible;
        if (!motif.empty()) {
            stream << " | " << motif;
        }
        entrees.push_back(stream.str());
    }

    void afficher() const {
        for (const std::string& entree : entrees) {
            std::cout << entree << '\n';
        }
    }
};

class Banque {
    std::map<std::string, Compte*> comptes;
    std::map<std::string, Utilisateur*> utilisateurs;
    JournalTrace trace;
    Utilisateur* currentUser = nullptr;
    int prochainNumeroCompte = 1000;

    void afficherCompte(const Compte& compte) const {
        std::cout << "Compte " << compte.getNumero()
                  << " | proprio: " << compte.getProprietaire()
                  << " | solde: " << std::fixed << std::setprecision(2) << compte.getSolde()
                  << " | bloque: " << (compte.getEstBloque() ? "oui" : "non")
                  << '\n';
    }

    std::string genererNumeroCompte() {
        return "CPT-" + std::to_string(++prochainNumeroCompte);
    }

public:
    Banque() {
        utilisateurs["admin"] = new Utilisateur{"admin", "admin123", "Administrateur", Role::ADMIN};
        utilisateurs["agent1"] = new Utilisateur{"agent1", "agent123", "Agent Dupont", Role::AGENT};
        utilisateurs["client1"] = new Utilisateur{"client1", "client123", "Jean Martin", Role::CLIENT};
    }

    ~Banque() {
        for (auto& compte : comptes) {
            delete compte.second;
        }
        for (auto& utilisateur : utilisateurs) {
            delete utilisateur.second;
        }
    }

    bool login(const std::string& login, const std::string& motDePasse) {
        const auto it = utilisateurs.find(login);
        if (it != utilisateurs.end() && it->second->mdp == motDePasse) {
            currentUser = it->second;
            return true;
        }
        return false;
    }

    void logout() { currentUser = nullptr; }

    Utilisateur* getUser() { return currentUser; }

    void ouvrirCompte(const std::string& proprietaire, int type, double parametre, double soldeInitial) {
        if (!currentUser || currentUser->role < Role::AGENT) {
            return;
        }

        const std::string numeroCompte = genererNumeroCompte();
        Compte* compte = nullptr;
        if (type == 1) {
            compte = new CompteCourant(numeroCompte, proprietaire, soldeInitial, parametre);
        } else {
            compte = new CompteEpargne(numeroCompte, proprietaire, soldeInitial, parametre);
        }

        comptes[compte->getNumero()] = compte;
        trace.enregistrer(currentUser->login, currentUser->role, "OUVERTURE", compte->getNumero());
        std::cout << "Compte " << compte->getNumero() << " cree";
        if (!proprietaire.empty()) {
            std::cout << " pour " << proprietaire;
        }
        std::cout << ".\n";
    }

    void validerCompte(const std::string& num) {
        const auto it = comptes.find(num);
        if (it != comptes.end()) {
            it->second->debloquer();
            trace.enregistrer(currentUser ? currentUser->login : "system",
                              currentUser ? currentUser->role : Role::ADMIN,
                              "VALIDATION", num);
            std::cout << "Compte active.\n";
        }
    }

    void bloquerCompte(const std::string& num, const std::string& motif) {
        const auto it = comptes.find(num);
        if (it != comptes.end()) {
            it->second->bloquer();
            trace.enregistrer(currentUser ? currentUser->login : "system",
                              currentUser ? currentUser->role : Role::ADMIN,
                              "BLOCAGE", num, motif);
            std::cout << "Compte bloque.\n";
        }
    }

    void debloquerCompte(const std::string& num, const std::string& motif) {
        const auto it = comptes.find(num);
        if (it != comptes.end()) {
            it->second->debloquer();
            trace.enregistrer(currentUser ? currentUser->login : "system",
                              currentUser ? currentUser->role : Role::ADMIN,
                              "DEBLOCAGE", num, motif);
            std::cout << "Compte debloque.\n";
        }
    }

    void deposer(const std::string& num, double montant, const std::string& libelle) {
        const auto it = comptes.find(num);
        if (it == comptes.end()) {
            return;
        }

        try {
            it->second->deposer(montant);
            trace.enregistrer(currentUser ? currentUser->login : "system",
                              currentUser ? currentUser->role : Role::ADMIN,
                              "DEPOT", num, libelle);
            std::cout << "Depot reussi.\n";
        } catch (const std::exception&) {
            std::cout << "Echec du depot.\n";
        }
    }

    void retirer(const std::string& num, double montant, const std::string& libelle) {
        const auto it = comptes.find(num);
        if (it != comptes.end() && it->second->retirer(montant)) {
            trace.enregistrer(currentUser ? currentUser->login : "system",
                              currentUser ? currentUser->role : Role::ADMIN,
                              "RETRAIT", num, libelle);
            std::cout << "Retrait reussi.\n";
            return;
        }
        std::cout << "Echec du retrait.\n";
    }

    void afficherTout() {
        if (comptes.empty()) {
            std::cout << "Aucun compte disponible.\n";
            return;
        }

        for (const auto& paire : comptes) {
            afficherCompte(*paire.second);
        }
    }

    void voirJournal() {
        if (currentUser && currentUser->role >= Role::AGENT) {
            if (trace.estVide()) {
                std::cout << "Aucune operation journalisee.\n";
                return;
            }

            trace.afficher();
        }
    }

    void genererReleve(const std::string& num) {
        const auto it = comptes.find(num);
        if (it == comptes.end()) {
            return;
        }

        afficherCompte(*it->second);
        for (const auto& operation : it->second->getHistorique()) {
            operation->afficher();
        }
    }

    void afficherMenu() {
        std::cout << "\n1. Login\n"
                  << "2. Logout\n"
                  << "3. Ouvrir compte\n"
                  << "4. Valider compte\n"
                  << "5. Bloquer compte\n"
                  << "6. Debloquer compte\n"
                  << "7. Deposer\n"
                  << "8. Retirer\n"
                  << "9. Afficher comptes\n"
                  << "10. Voir journal\n"
                  << "11. Generer releve\n"
                  << "0. Quitter\n";
    }

    void traiterChoix(int choix) {
        std::string loginUtilisateur;
        std::string motDePasse;
        std::string idCompte;
        std::string motif;
        std::string libelle;
        double montant = 0.0;
        double parametre = 0.0;
        double soldeInitial = 0.0;
        int type = 0;

        switch (choix) {
            case 1:
                std::cout << "Login: ";
                std::cin >> loginUtilisateur;
                std::cout << "Mot de passe: ";
                std::cin >> motDePasse;
                std::cout << (this->login(loginUtilisateur, motDePasse) ? "Connexion reussie.\n" : "Echec de connexion.\n");
                break;
            case 2:
                logout();
                std::cout << "Deconnexion.\n";
                break;
            case 3:
                std::cout << "ID compte: ";
                std::cin >> idCompte;
                std::cout << "Type (1=courant, 2=epargne): ";
                std::cin >> type;
                std::cout << "Parametre (decouvert ou taux): ";
                std::cin >> parametre;
                std::cout << "Solde initial: ";
                std::cin >> soldeInitial;
                ouvrirCompte(idCompte, type, parametre, soldeInitial);
                break;
            case 4:
                std::cout << "ID compte: ";
                std::cin >> idCompte;
                validerCompte(idCompte);
                break;
            case 5:
                std::cout << "ID compte: ";
                std::cin >> idCompte;
                std::cout << "Motif: ";
                std::cin >> motif;
                bloquerCompte(idCompte, motif);
                break;
            case 6:
                std::cout << "ID compte: ";
                std::cin >> idCompte;
                std::cout << "Motif: ";
                std::cin >> motif;
                debloquerCompte(idCompte, motif);
                break;
            case 7:
                std::cout << "ID compte: ";
                std::cin >> idCompte;
                std::cout << "Montant: ";
                std::cin >> montant;
                std::cout << "Libelle: ";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::getline(std::cin, libelle);
                deposer(idCompte, montant, libelle);
                break;
            case 8:
                std::cout << "ID compte: ";
                std::cin >> idCompte;
                std::cout << "Montant: ";
                std::cin >> montant;
                std::cout << "Libelle: ";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::getline(std::cin, libelle);
                retirer(idCompte, montant, libelle);
                break;
            case 9:
                afficherTout();
                break;
            case 10:
                voirJournal();
                break;
            case 11:
                std::cout << "ID compte: ";
                std::cin >> idCompte;
                genererReleve(idCompte);
                break;
            default:
                break;
        }
    }
};

