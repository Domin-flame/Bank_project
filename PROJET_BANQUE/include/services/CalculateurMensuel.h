#ifndef CALCULATEUR_MENSUEL_H
#define CALCULATEUR_MENSUEL_H

#include "../core/Compte.h"

class CalculateurMensuel {
public:
    static void appliquerFraisTenue(Compte& c, double frais);
    static void traiterInteretsEpargne(class CompteEpargne& ce);
};

#endif