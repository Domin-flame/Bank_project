#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <algorithm>

// ─────────────────────────────────────────────
// Utilitaire : horodatage
// ─────────────────────────────────────────────
std::string maintenant() {
    std::time_t t = std::time(nullptr);
    std::tm* tm_info = std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(tm_info, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

// ─────────────────────────────────────────────
// Enum : type de compte
// ─────────────────────────────────────────────
enum class TypeCompte { COURANT, EPARGNE };

std::string typeToString(TypeCompte t) {
    return (t == TypeCompte::COURANT) ? "Courant" : "Epargne";
}

// ─────────────────────────────────────────────
// Classe Operation
// ─────────────────────────────────────────────
class Operation {
public:
    enum class Type { DEPOT, RETRAIT, VIREMENT_DEBIT, VIREMENT_CREDIT };

    int         id;
    Type        type;
    double      montant;
    std::string libelle;
    std::string horodatage;
    bool        validee;

    Operation(int id, Type type, double montant, const std::string& libelle)
        : id(id), type(type), montant(montant),
          libelle(libelle), horodatage(maintenant()), validee(false) {}

    std::string typeStr() const {
        switch (type) {
            case Type::DEPOT:           return "Dépôt";
            case Type::RETRAIT:         return "Retrait";
            case Type::VIREMENT_DEBIT:  return "Virement (débit)";
            case Type::VIREMENT_CREDIT: return "Virement (crédit)";
        }
        return "?";
    }

    void afficher() const {
        std::cout << "  [Op#" << id << "] "
                  << typeStr()
                  << " | " << std::fixed << std::setprecision(2) << montant << " EUR"
                  << " | " << libelle
                  << " | " << horodatage
                  << " | " << (validee ? "Validée" : "En attente")
                  << "\n";
    }
};

// ─────────────────────────────────────────────
// Classe Compte (base)
// ─────────────────────────────────────────────
class Compte {
protected:
    static int compteurOp;

    std::string          numero;
    double               solde;
    TypeCompte           type;
    std::string          dateOuverture;
    bool                 bloque;
    std::vector<Operation> historique;

public:
    Compte(const std::string& numero, double soldeInitial, TypeCompte type)
        : numero(numero), solde(soldeInitial),
          type(type), dateOuverture(maintenant()), bloque(false) {}

    virtual ~Compte() = default;

    // ── Accesseurs ──────────────────────────
    std::string getNumero()        const { return numero; }
    double      getSolde()         const { return solde; }
    TypeCompte  getType()          const { return type; }
    bool        estBloque()        const { return bloque; }

    // ── Blocage / déblocage ─────────────────
    void bloquer()   { bloque = true;  std::cout << "[INFO] Compte " << numero << " bloqué.\n"; }
    void debloquer() { bloque = false; std::cout << "[INFO] Compte " << numero << " débloqué.\n"; }

    // ── Vérification commune ────────────────
    void verifierDisponibilite() const {
        if (bloque) throw std::runtime_error("Compte " + numero + " est bloqué.");
    }

    // ── Dépôt ───────────────────────────────
    virtual void deposer(double montant, const std::string& libelle = "Dépôt") {
        verifierDisponibilite();
        if (montant <= 0) throw std::invalid_argument("Le montant doit être positif.");
        solde += montant;
        enregistrerOperation(Operation::Type::DEPOT, montant, libelle);
        std::cout << "[DÉPÔT] +" << montant << " EUR sur " << numero
                  << " → Solde : " << solde << " EUR\n";
    }

    // ── Retrait ─────────────────────────────
    virtual void retirer(double montant, const std::string& libelle = "Retrait") {
        verifierDisponibilite();
        if (montant <= 0) throw std::invalid_argument("Le montant doit être positif.");
        verifierSolde(montant);
        solde -= montant;
        enregistrerOperation(Operation::Type::RETRAIT, montant, libelle);
        std::cout << "[RETRAIT] -" << montant << " EUR sur " << numero
                  << " → Solde : " << solde << " EUR\n";
    }

    // ── Virement vers un autre compte ───────
    void virer(Compte& destination, double montant, const std::string& libelle = "Virement") {
        verifierDisponibilite();
        destination.verifierDisponibilite();
        if (montant <= 0) throw std::invalid_argument("Le montant doit être positif.");
        verifierSolde(montant);

        // Débit source
        solde -= montant;
        enregistrerOperation(Operation::Type::VIREMENT_DEBIT, montant,
                             libelle + " → " + destination.getNumero());

        // Crédit destination
        destination.solde += montant;
        destination.enregistrerOperation(Operation::Type::VIREMENT_CREDIT, montant,
                                         libelle + " ← " + numero);

        std::cout << "[VIREMENT] " << montant << " EUR : "
                  << numero << " → " << destination.getNumero() << "\n";
        std::cout << "  Solde " << numero << " : " << solde << " EUR\n";
        std::cout << "  Solde " << destination.getNumero()
                  << " : " << destination.solde << " EUR\n";
    }

    // ── Annulation d'opération (< 24 h) ─────
    bool annulerOperation(int idOp) {
        for (auto& op : historique) {
            if (op.id == idOp && !op.validee) {
                // Inversion comptable
                if (op.type == Operation::Type::DEPOT)
                    solde -= op.montant;
                else if (op.type == Operation::Type::RETRAIT)
                    solde += op.montant;
                else {
                    std::cout << "[ERREUR] Annulation d'un virement : contacter l'administrateur.\n";
                    return false;
                }
                historique.erase(std::find_if(historique.begin(), historique.end(),
                    [idOp](const Operation& o){ return o.id == idOp; }));
                std::cout << "[ANNULATION] Op#" << idOp << " annulée. Solde : " << solde << " EUR\n";
                return true;
            }
        }
        std::cout << "[ERREUR] Opération introuvable ou déjà validée.\n";
        return false;
    }

    // ── Validation mensuelle ─────────────────
    void validerOperations() {
        for (auto& op : historique) op.validee = true;
        std::cout << "[VALIDATION] Toutes les opérations de " << numero << " ont été validées.\n";
        appliquerReglesMenusuelles();
    }

    // ── Historique ───────────────────────────
    void afficherHistorique() const {
        std::cout << "\n=== Historique " << numero
                  << " [" << typeToString(type) << "] ===\n";
        std::cout << "Solde actuel : " << std::fixed << std::setprecision(2)
                  << solde << " EUR\n";
        if (historique.empty()) { std::cout << "  Aucune opération.\n"; return; }
        for (const auto& op : historique) op.afficher();
    }

protected:
    // ── Enregistrement interne ───────────────
    void enregistrerOperation(Operation::Type t, double montant, const std::string& lib) {
        historique.emplace_back(++compteurOp, t, montant, lib);
    }

    // ── Vérification du solde (polymorphe) ──
    virtual void verifierSolde(double montant) const {
        if (solde < montant)
            throw std::runtime_error("Solde insuffisant sur " + numero + ".");
    }

    // ── Règles mensuelles (polymorphe) ──────
    virtual void appliquerReglesMenusuelles() {}
};

int Compte::compteurOp = 0;

// ─────────────────────────────────────────────
// Sous-classe : CompteCourant
// ─────────────────────────────────────────────
class CompteCourant : public Compte {
    double decouvertAutorise;
public:
    CompteCourant(const std::string& num, double solde, double decouvert = 500.0)
        : Compte(num, solde, TypeCompte::COURANT), decouvertAutorise(decouvert) {}

protected:
    void verifierSolde(double montant) const override {
        if (solde - montant < -decouvertAutorise)
            throw std::runtime_error("Découvert autorisé (" +
                std::to_string(decouvertAutorise) + " EUR) dépassé sur " + getNumero() + ".");
    }

    void appliquerReglesMenusuelles() override {
        double frais = 5.0;
        solde -= frais;
        std::cout << "[FRAIS] Frais de tenue de compte : -" << frais
                  << " EUR | Solde : " << solde << " EUR\n";
    }
};

// ─────────────────────────────────────────────
// Sous-classe : CompteEpargne
// ─────────────────────────────────────────────
class CompteEpargne : public Compte {
    double tauxInteret; // annuel, ex: 0.03 = 3%
public:
    CompteEpargne(const std::string& num, double solde, double taux = 0.03)
        : Compte(num, solde, TypeCompte::EPARGNE), tauxInteret(taux) {}

protected:
    void appliquerReglesMenusuelles() override {
        double interets = solde * (tauxInteret / 12.0);
        solde += interets;
        std::cout << "[INTÉRÊTS] +" << std::fixed << std::setprecision(2)
                  << interets << " EUR | Solde : " << solde << " EUR\n";
    }
};

// ─────────────────────────────────────────────
// Classe Client
// ─────────────────────────────────────────────
class Client {
    std::string nom;
    std::string id;
    std::vector<Compte*> comptes;
public:
    Client(const std::string& id, const std::string& nom) : id(id), nom(nom) {}

    void ajouterCompte(Compte* c) { comptes.push_back(c); }

    Compte* trouverCompte(const std::string& num) {
        for (auto* c : comptes)
            if (c->getNumero() == num) return c;
        throw std::runtime_error("Compte " + num + " non trouvé pour " + nom);
    }

    void afficherComptes() const {
        std::cout << "\n=== Client : " << nom << " [" << id << "] ===\n";
        for (const auto* c : comptes)
            c->afficherHistorique();
    }

    std::string getNom() const { return nom; }
};
