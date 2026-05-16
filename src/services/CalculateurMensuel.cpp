#include "../../include/services/CalculateurMensuel.h"
#include "../../include/core/CompteEpargne.h"
#include "../../include/core/Compte.h"
#include <ctime>

void CalculateurMensuel::appliquerInterets(CompteEpargne& c) {
    // Regle : taux stocke en pourcentage annuel (ex: 2.0 pour 2%)
    // Interets mensuels = solde * (taux / 100) / 12
	double interets = c.getSolde() * (c.getTaux() / 100.0) / 12.0;
	c.deposer(interets, "INTERETS MENSUELS", "SYSTEME");
}
void CalculateurMensuel::preleverFrais(Compte& c) {
// Prelevement forfaitaire de frais de tenue de compte
c.retirer(5.0, "FRAIS TENUE COMPTE", "SYSTEME");
}
void CalculateurMensuel::annulerOperation(Compte& c, int indexOp) {
// Verification de la regle des 24h
// Si OK, on inverse le montant de l'operation
	auto hist = c.getHistorique();
	if (indexOp < 0 || indexOp >= static_cast<int>(hist.size())) {
		std::cout << "Index d'operation invalide." << std::endl;
		return;
	}
    
	auto op = hist[indexOp];
	std::time_t now = std::time(nullptr);
	std::time_t opTime = op->date;
    
	// Verifier si moins de 24h
	if ((now - opTime) > 86400) {
		std::cout << "Annulation impossible : l'operation date de plus de 24h." << std::endl;
		return;
	}
    
	// Inverser l'operation
	if (op->type == TypeOperation::DEPOT) {
		c.retirer(op->montant, "ANNULATION " + op->libelle, "SYSTEME");
	} else if (op->type == TypeOperation::RETRAIT) {
		c.deposer(op->montant, "ANNULATION " + op->libelle, "SYSTEME");
	}
	std::cout << "Operation annulee avec succes." << std::endl;
}

void CalculateurMensuel::appliquerFraisTenue(Compte& c, double frais) {
	c.retirer(frais, "FRAIS TENUE COMPTE", "SYSTEME");
}

void CalculateurMensuel::traiterInteretsEpargne(CompteEpargne& ce) {
	CalculateurMensuel calc;
	calc.appliquerInterets(ce);
}