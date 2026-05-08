#include "../../include/core/CompteCourant.h"

CompteCourant::CompteCourant(
  std::string num, std::string proprio,
  double sol, double dec) : Compte(num, proprio, sol) {
  decouvertAutorise = dec;

 }
 bool CompteCourant::retirer(

    double m) {
  if (estBloque) return false;
  // Autorise jusqu'au decouvert
  if (solde - m >= -decouvertAutorise){
    solde -= m;
    return true;
  }
  return false;
}