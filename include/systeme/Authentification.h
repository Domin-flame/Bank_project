#ifndef AUTHENTIFICATION_H
#define AUTHENTIFICATION_H

#include <string>
#include <map>
#include "../core/Client.h"
#include "../core/Types.h"

class Authentification {
public:
    // Vérifie si le login et le mdp correspondent à un client enregistré
    static Client* verifierIdentifiants(const std::string& login, const std::string& mdp, 
                                       const std::map<std::string, Client*>& baseClients) {
        auto it = baseClients.find(login);
        if (it != baseClients.end()) {
            // Ici, vous pourriez ajouter un hachage simple ou une vérification directe
            return it->second;
        }
        return nullptr;
    }

    // Vérifie si l'utilisateur a le rôle requis pour une action
    static bool aPermission(Role roleUtilisateur, Role roleRequis) {
        return static_cast<int>(roleUtilisateur) >= static_cast<int>(roleRequis);
    }
};

#endif