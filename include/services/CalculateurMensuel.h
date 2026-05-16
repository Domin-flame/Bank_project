#ifndef CALCULATEUR_MENSUEL_H
#define CALCULATEUR_MENSUEL_H

#include "core/Compte.h"

class CompteEpargne;

class CalculateurMensuel {
public:
    static void appliquerFraisTenue(Compte& c, double frais);
    static void traiterInteretsEpargne(CompteEpargne& ce);
    void appliquerInterets(CompteEpargne &c);
    void preleverFrais(Compte &c);
    void annulerOperation(Compte &c, int indexOp);
};

#endif