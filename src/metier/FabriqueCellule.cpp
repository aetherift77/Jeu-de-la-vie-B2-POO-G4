#include "metier/FabriqueCellule.h"

#include "metier/EtatMort.h"
#include "metier/EtatVivant.h"

#include <cctype>
#include <stdexcept>
#include <utility>

FabriqueCellule::FabriqueCellule() {
    enregistrer('0', [] { return std::make_unique<Cellule>(std::make_unique<EtatMort>()); });
    enregistrer('1', [] { return std::make_unique<Cellule>(std::make_unique<EtatVivant>()); });
}

void FabriqueCellule::enregistrer(char code, Createur createur) {
    if (std::isspace(static_cast<unsigned char>(code)) || !std::isprint(static_cast<unsigned char>(code))) {
        throw std::invalid_argument("un code de cellule doit être un caractère visible");
    }
    if (connait(code)) {
        throw std::invalid_argument(std::string("le code de cellule '") + code + "' est déjà utilisé");
    }
    if (!createur) {
        throw std::invalid_argument("un type de cellule doit avoir une fonction de création");
    }
    createurs[code] = std::move(createur);
}

bool FabriqueCellule::connait(char code) const {
    return createurs.count(code) > 0;
}

std::unique_ptr<Cellule> FabriqueCellule::creer(char code) const {
    auto trouve = createurs.find(code);
    if (trouve == createurs.end()) {
        throw std::invalid_argument(std::string("code de cellule inconnu : '") + code + "'");
    }
    return trouve->second();
}

std::string FabriqueCellule::codesAcceptes() const {
    std::string liste;
    for (const auto& paire : createurs) {
        if (!liste.empty()) {
            liste += ", ";
        }
        liste += paire.first;
    }
    return liste;
}
