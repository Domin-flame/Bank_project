#include "../../include/core/Compte.h"

#include <stdexcept>
#include <memory>

Compte::Compte(std::string num, std::string proprio, double initial)
    : numero(num), proprietaire(proprio), solde(initial), estBloque(false), etat(EtatCompte::EN_ATTENTE) {}

void Compte::deposer(double montant) {
    if (estBloque) {
        throw std::runtime_error("Compte bloque");
    }
    if (etat == EtatCompte::EN_ATTENTE) {
        throw std::runtime_error("Compte en attente de validation");
    }
    if (montant <= 0) {
        throw std::invalid_argument("Montant invalide");
    }

    solde += montant;
    if (solde >= 0 && etat != EtatCompte::BLOQUE) {
        etat = EtatCompte::ACTIF;
    }
    historique.push_back(std::make_shared<Operation>(montant, TypeOperation::DEPOT, "Depot especes"));
}

void Compte::bloquer() {
    estBloque = true;
    etat = EtatCompte::BLOQUE;
}

void Compte::debloquer() {
    estBloque = false;
    etat = EtatCompte::ACTIF;
}

bool Compte::getEstBloque() const {
    return estBloque;
}

EtatCompte Compte::getEtat() const {
    return etat;
}

std::string Compte::getNumero() const {
    return numero;
}

std::string Compte::getProprietaire() const {
    return proprietaire;
}

double Compte::getSolde() const {
    return solde;
}

const std::vector<std::shared_ptr<Operation>>& Compte::getHistorique() const {
    return historique;
}

void Compte::setEtat(EtatCompte e) {
    etat = e;
    estBloque = (e == EtatCompte::BLOQUE);
}

void Compte::deposer(double montant, std::string lib, std::string aut) {
    if (estBloque) {
        throw std::runtime_error("Compte bloque");
    }
    if (etat == EtatCompte::EN_ATTENTE) {
        throw std::runtime_error("Compte en attente de validation");
    }
    if (montant <= 0) {
        throw std::invalid_argument("Montant invalide");
    }
    solde += montant;
    if (solde >= 0 && etat != EtatCompte::BLOQUE) {
        etat = EtatCompte::ACTIF;
    }
    historique.push_back(std::make_shared<Operation>(montant, TypeOperation::DEPOT, lib, aut));
}

bool Compte::retirer(double m, std::string lib, std::string aut) {
    if (estBloque || etat == EtatCompte::EN_ATTENTE) return false;
    if (solde >= m) {
        solde -= m;
        if (solde < 0) {
            etat = EtatCompte::SOLDE_NEGATIF;
        } else if (etat != EtatCompte::BLOQUE) {
            etat = EtatCompte::ACTIF;
        }
        historique.push_back(std::make_shared<Operation>(m, TypeOperation::RETRAIT, lib, aut));
        return true;
    }
    return false;
}