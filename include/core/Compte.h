#ifndef COMPTE_H
#define COMPTE_H
#include <string>
#include <vector>
#include <memory>
#include "Types.h"
#include "../operations/Operation.h"

class Compte {
protected:
    std::string numero;
    std::string proprietaire;
    double solde;
    bool estBloque;
    EtatCompte etat;
    std::vector<std::shared_ptr<Operation>> historique;
public:
    Compte(std::string num, std::string proprio, double initial);
    virtual ~Compte() = default;
    virtual void deposer(double montant);
    virtual void deposer(double montant, std::string lib, std::string aut);
    virtual bool retirer(double m) = 0;
    virtual bool retirer(double m, std::string lib, std::string aut);
    void bloquer();
    void debloquer();
    bool getEstBloque() const;
    EtatCompte getEtat() const;
    std::string getNumero() const;
    std::string getProprietaire() const;
    double getSolde() const;
    const std::vector<std::shared_ptr<Operation>>& getHistorique() const;
    void setEtat(EtatCompte e);
};

#endif