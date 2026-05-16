#include "../../include/core/CompteCourant.h"

CompteCourant::CompteCourant(
  std::string num, std::string proprio,
  double sol, double dec) : Compte(num, proprio, sol) {
  decouvertAutorise = dec;

 }
 bool CompteCourant::retirer(

    double m) {
  return retirer(m, "Retrait especes", "SYSTEME");
}

bool CompteCourant::retirer(double m, std::string lib, std::string aut) {
  if (estBloque || etat == EtatCompte::EN_ATTENTE) return false;
  // Autorise jusqu'au decouvert
  if (solde - m >= -decouvertAutorise){
    solde -= m;
    if (solde < 0) {
      etat = EtatCompte::SOLDE_NEGATIF;
    } else {
      etat = EtatCompte::ACTIF;
    }
    historique.push_back(std::make_shared<Operation>(m, TypeOperation::RETRAIT, lib, aut));
    return true;
  }
  return false;
}