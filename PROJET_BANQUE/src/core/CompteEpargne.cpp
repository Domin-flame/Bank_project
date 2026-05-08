 // CompteEpargne.cpp
#include "../../include/core/CompteEpargne.h"

 CompteEpargne::CompteEpargne(

  std::string num, std::string proprio,
  double sol, double taux) : Compte(num, proprio, sol){
  tauxInteret = taux;

 }

 bool CompteEpargne::retirer(double m) {
  if (estBloque) return false;
  if (solde >= m) {
    solde -= m;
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

}

double CompteEpargne::getTaux() const {
  return tauxInteret;
}