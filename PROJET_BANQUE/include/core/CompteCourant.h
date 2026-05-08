#include "Compte.h"

class CompteCourant : public Compte {
 private:

  double decouvertAutorise;
 public:

  CompteCourant(std::string num,
    std::string proprio, double sol, double decouvert);
  // Override : autorise le decouvert
  bool retirer(double m) override;
  double getDecouvert() const;
};