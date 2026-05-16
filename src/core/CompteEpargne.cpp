 // CompteEpargne.cpp
#include "../../include/core/CompteEpargne.h"

 CompteEpargne::CompteEpargne(

  std::string num, std::string proprio,
  double sol, double taux) : Compte(num, proprio, sol){
  tauxInteret = taux;

 }

 bool CompteEpargne::retirer(double m) {
  if (estBloque || etat == EtatCompte::EN_ATTENTE) return false;
  if (solde >= m) {
    solde -= m;
    if (solde >= 0 && etat != EtatCompte::BLOQUE) {
      etat = EtatCompte::ACTIF;
    }
    return true;
  }
  return false;
}
double CompteEpargne::
    calculerInterets() const {
  return solde * tauxInteret / 100;
}
 void CompteEpargne::

    appliquerInterets() {
  solde += calculerInterets();
  if (solde >= 0 && etat != EtatCompte::BLOQUE) {
    etat = EtatCompte::ACTIF;
  }

}

double CompteEpargne::getTaux() const {
  return tauxInteret;
}