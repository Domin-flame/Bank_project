#ifndef BANQUE_H
#define BANQUE_H

#include <map>
#include <string>
#include <memory>
#include <iostream>
#include "../core/Compte.h"
#include "../core/CompteCourant.h"
#include "../core/CompteEpargne.h"
#include "Journalisation.h"

struct User {
    Role role;
    std::string login;
};

class Banque {
private:
    std::map<std::string, Compte*> comptes;
    std::string sessionAuteur;
    User* currentUser = nullptr;
public:
    Banque();
    // Authentication
    bool login(const std::string& login, const std::string& mdp);
    void logout();
    User* getUser();

    // Account operations
    void afficherTout();
    void deposer(const std::string& num, double montant, const std::string& lib);
    void retirer(const std::string& num, double montant, const std::string& lib);
    void genererReleve(const std::string& num);
    void virement(const std::string& numSource, const std::string& numDest, double montant);
    void annulerOperation(const std::string& num, int indexOp);

    // Account lifecycle
    void ouvrirCompte(const std::string& proprietaire, int typeCompte, double parametre, double montantInitial);
    void validerCompte(const std::string& num);
    void bloquerCompte(const std::string& num, const std::string& motif);
    void debloquerCompte(const std::string& num, const std::string& motif);
    void afficherMesComptes(); // Pour que le client voit ses soldes
    
    // Utilities
    void voirJournal();
    void afficherMenuPrincipal();

    // ... dans la section public de la classe Banque ...
    void demanderChequier(const std::string& num);
    void declarerCartePerdue();
    
    // Mensuel : interets et frais
    void traiterMensuel();
    
};

#endif