#include "Compte.h"

class CompteEpargne : public Compte {
 private:

  double tauxInteret;
 public:
  CompteEpargne(std::string num,
      std::string proprio, double sol, double taux);
  bool retirer(double m) override;
  // Calcule et applique les interets
  double calculerInterets() const;
  void appliquerInterets();
  double getTaux() const;
};