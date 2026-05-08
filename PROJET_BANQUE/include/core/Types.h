#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <limits>

using namespace std;

// ─────────────────────────────────────────────────────────────
//  TYPES ET ÉNUMÉRATIONS
// ─────────────────────────────────────────────────────────────

enum class EtatCompte {
    EN_ATTENTE,
    ACTIF,
    SOLDE_NEGATIF,
    BLOQUE,
    INVESTIGATION,
    CLOTURE
};

enum class TypeCompte {
    COURANT,
    EPARGNE
};

enum class Role {
    CLIENT = 1,
    AGENT = 2,
    ADMIN = 3
};

enum class TypeOperation {
    DEPOT,
    RETRAIT,
    VIREMENT_INTERNE,
    VIREMENT_EXTERNE,
    INTERETS,
    FRAIS_TENUE,
    ANNULATION
};