#include "metier/EtatMort.h"

bool EtatMort::estVivante() const {
    return false;
}

char EtatMort::versCaractere() const {
    return '0';
}

std::unique_ptr<EtatCellule> EtatMort::cloner() const {
    return std::make_unique<EtatMort>();
}
