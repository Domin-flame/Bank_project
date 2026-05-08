#include "Compte.h"
#include <vector>
class Client {
 private:
  std::string id;
  std::string nom;
  std::string prenom;
  std::string email;
  std::vector<Compte*> comptes;
 public:
  Client(std::string i, std::string n,
    std::string p, std::string e);
  void ajouterCompte(Compte* c);
  bool supprimerCompte(std::string num);
  double consulterSolde(std::string num);
  void demanderChequier();
  void declarerCartePerdue();
  ~Client();
 };