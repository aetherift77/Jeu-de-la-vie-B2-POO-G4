#include "metier/EtatVivant.h"

bool EtatVivant::estVivante() const {
    return true;
}

char EtatVivant::versCaractere() const {
    return '1';
}

std::unique_ptr<EtatCellule> EtatVivant::cloner() const {
    return std::make_unique<EtatVivant>();
}
