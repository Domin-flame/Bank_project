#include "../../include/core/Compte.h"

#include <stdexcept>

Compte::Compte(std::string num, std::string proprio, double initial)
    : numero(num), proprietaire(proprio), solde(initial), estBloque(false) {}

void Compte::deposer(double montant) {
    if (estBloque) {
        throw std::runtime_error("Compte bloque");
    }
    if (montant <= 0) {
        throw std::invalid_argument("Montant invalide");
    }

    solde += montant;
    historique.push_back(std::make_shared<Operation>(montant, TypeOperation::DEPOT, "Depot especes"));
}

void Compte::bloquer() {
    estBloque = true;
}

void Compte::debloquer() {
    estBloque = false;
}

bool Compte::getEstBloque() const {
    return estBloque;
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