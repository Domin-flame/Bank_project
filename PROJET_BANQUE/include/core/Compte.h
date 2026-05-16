#ifndef COMPTE_H
#define COMPTE_H

#include <string>
#include <vector>
#include <memory>
#include "../operations/Operation.h"

class Compte {
protected:
    std::string numero;
    std::string proprietaire;
    double solde;
    bool estBloque;
    std::vector<std::shared_ptr<Operation>> historique;

public:
    Compte(std::string num, std::string proprio, double initial);
    virtual ~Compte() = default;

    virtual void deposer(double montant);
    virtual bool retirer(double montant) = 0; // Méthode abstraite
    
    void bloquer();
    void debloquer();
    
    // Getters
    std::string getNumero() const;
    std::string getProprietaire() const;
    double getSolde() const;
    bool getEstBloque() const;
    const std::vector<std::shared_ptr<Operation>>& getHistorique() const;
};

#endif