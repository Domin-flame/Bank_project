#include "../../include/services/CalculateurMensuel.h"
#include "../../include/core/CompteEpargne.h"

void CalculateurMensuel::appliquerFraisTenue(Compte& c, double frais) {
    // Logique de retrait forcé pour frais
    // Appel à une méthode protégée ou amie pour modifier le solde
}

void CalculateurMensuel::traiterInteretsEpargne(CompteEpargne& ce) {
    double interets = ce.getSolde() * (ce.getTaux() / 12.0);
    ce.deposer(interets); // Utilise la méthode dépôt pour tracer l'opération
}