#include "extensions/obstacles/CelluleObstacle.h"

#include <utility>

CelluleObstacle::CelluleObstacle(std::unique_ptr<EtatCellule> etatFixe) : Cellule(std::move(etatFixe)) {}

void CelluleObstacle::preparerEtatSuivant(const Regle&, int) {
    // Rien : l'état d'un obstacle ne change pas. etatSuivant reste vide, donc
    // appliquerEtatSuivant() renverra false (aucun changement).
}

bool CelluleObstacle::estObstacle() const {
    return true;
}

char CelluleObstacle::versCaractere() const {
    return estVivante() ? CODE_VIVANT : CODE_MORT;
}
