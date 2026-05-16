#include "../../include/operations/Operation.h"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
std::string typeOperationToString(TypeOperation type) {
    switch (type) {
        case TypeOperation::DEPOT: return "DEPOT";
        case TypeOperation::RETRAIT: return "RETRAIT";
        case TypeOperation::VIREMENT_INTERNE: return "VIREMENT_IN";
        case TypeOperation::VIREMENT_EXTERNE: return "VIREMENT_OUT";
        case TypeOperation::INTERETS: return "INTERETS";
        case TypeOperation::FRAIS_TENUE: return "FRAIS_TENUE";
        case TypeOperation::ANNULATION: return "ANNULATION";
        default: return "INCONNU";
    }
}

std::string formatDate(std::time_t value) {
    std::tm* localTime = std::localtime(&value);
    std::ostringstream stream;
    stream << std::put_time(localTime, "%Y-%m-%d %H:%M:%S");
    return stream.str();
}
} // namespace

Operation::Operation(double mnt, TypeOperation t, std::string lib)
    : date(std::time(nullptr)), montant(mnt), type(t), libelle(lib) {}

void Operation::afficher() const {
    std::cout << "  [" << formatDate(date) << "] "
              << std::setw(15) << std::left << typeOperationToString(type)
              << " | " << std::setw(10) << std::right << std::fixed << std::setprecision(2)
              << montant << " F"
              << " | " << libelle << std::endl;
}
