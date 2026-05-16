#ifndef GESTIONNAIRE_FLUX_H
#define GESTIONNAIRE_FLUX_H
#include <string>
#include <iostream>
#include <vector>
#include <memory>
#include "../core/Compte.h"
#include "../core/Types.h"
#include "../Journalisation.h"

/**
 * @brief Service statique pour gérer les flux financiers entre comptes.
 * Respecte les contraintes du Sujet 2 : Traçabilité et Sécurité.
 */
class GestionnaireFlux {
public:
    // Effectue un virement entre deux comptes en utilisant le polymorphisme
    static bool effectuerVirement(Compte& source, Compte& destination, double montant, const std::string& auteur) {
        try {
            // 1. Sécurité : Vérification du blocage
            if (source.getEstBloque() || destination.getEstBloque()) {
                Journalisation::logEvenement(auteur, "ÉCHEC VIREMENT : Compte bloqué (" + source.getNumero() + ")");
                return false;
            }

            // 2. Sécurité : Vérification du montant
            if (montant <= 0) return false;

            // 3. Exécution : Retrait sur source (gère le découvert via polymorphisme)
            if (source.retirer(montant, "Virement vers " + destination.getNumero(), auteur)) {
                
                // 4. Exécution : Dépôt sur destination
                destination.deposer(montant, "Virement reçu de " + source.getNumero(), auteur);
                
                // 5. Traçabilité Sujet 2
                Journalisation::logEvenement(auteur, "VIREMENT RÉUSSI : " + std::to_string(montant) + " EUR");
                
                // 6. Détection de fraude (Seuil arbitraire)
                if (montant > 5000.0) {
                    source.setEtat(EtatCompte::INVESTIGATION);
                    Journalisation::logEvenement("SYSTEME", "ALERTE : Compte " + source.getNumero() + " suspecté de fraude.");
                }
                
                return true;
            }
            
            Journalisation::logEvenement(auteur, "ÉCHEC VIREMENT : Solde insuffisant (" + source.getNumero() + ")");
            return false;

        } catch (const std::exception& e) {
            Journalisation::logEvenement("ERREUR", e.what());
            return false;
        }
    }
};

#endif