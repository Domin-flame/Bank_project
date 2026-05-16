#ifndef UTILS_H
#define UTILS_H
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <limits>
#include "../core/Types.h"

using namespace std;

inline string horodatage() {
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << put_time(ltm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

inline string etatToString(EtatCompte e) {
    switch (e) {
        case EtatCompte::EN_ATTENTE:    return "EN_ATTENTE";
        case EtatCompte::ACTIF:         return "ACTIF";
        case EtatCompte::SOLDE_NEGATIF: return "SOLDE_NEGATIF";
        case EtatCompte::BLOQUE:        return "BLOQUE";
        case EtatCompte::INVESTIGATION: return "INVESTIGATION";
        case EtatCompte::CLOTURE:       return "CLOTURE";
        default:                        return "INCONNU";
    }
}

inline string roleToString(Role r) {
    switch (r) {
        case Role::CLIENT: return "CLIENT";
        case Role::AGENT:  return "AGENT";
        case Role::ADMIN:  return "ADMIN";
        default:           return "INCONNU";
    }
}

#endif
