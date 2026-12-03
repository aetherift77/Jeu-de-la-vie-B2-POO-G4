#include "metier/Grille.h"
#include "metier/EtatMort.h"

#include <stdexcept>
#include <string>
#include <utility>

Grille::Grille(int lignes, int colonnes) : nbLignes(lignes), nbColonnes(colonnes) {
    if (lignes <= 0 || colonnes <= 0) {
        throw std::invalid_argument("les dimensions de la grille doivent être strictement positives");
    }
    cellules.resize(lignes);
    for (int l = 0; l < lignes; ++l) {
        cellules[l].reserve(colonnes);
        for (int c = 0; c < colonnes; ++c) {
            cellules[l].push_back(std::make_unique<Cellule>(std::make_unique<EtatMort>()));
        }
    }
}

int Grille::getNbLignes() const {
    return nbLignes;
}

int Grille::getNbColonnes() const {
    return nbColonnes;
}

void Grille::verifierPosition(int l, int c) const {
    if (l < 0 || l >= nbLignes || c < 0 || c >= nbColonnes) {
        throw std::out_of_range("position (" + std::to_string(l) + ", " + std::to_string(c)
                                + ") hors de la grille");
    }
}

const Cellule& Grille::getCellule(int l, int c) const {
    verifierPosition(l, c);
    return *cellules[l][c];
}

void Grille::placerCellule(int l, int c, std::unique_ptr<Cellule> cellule) {
    verifierPosition(l, c);
    if (!cellule) {
        throw std::invalid_argument("impossible de placer une cellule nulle");
    }
    cellules[l][c] = std::move(cellule);
}

int Grille::compterVoisinesVivantes(int l, int c) const {
    int nb = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dl == 0 && dc == 0) {
                continue;  // on ne compte pas la cellule elle-même
            }
            int nl = l + dl;
            int nc = c + dc;
            if (nl >= 0 && nl < nbLignes && nc >= 0 && nc < nbColonnes
                && cellules[nl][nc]->estVivante()) {
                ++nb;
            }
        }
    }
    return nb;
}

bool Grille::calculerGenerationSuivante(const Regle& regle) {
    // Passe 1 : état t+1 de chaque cellule, sans modifier l'état actuel.
    for (int l = 0; l < nbLignes; ++l) {
        for (int c = 0; c < nbColonnes; ++c) {
            int nbVoisines = compterVoisinesVivantes(l, c);
            cellules[l][c]->preparerEtatSuivant(regle, nbVoisines);
        }
    }

    // Passe 2 : on applique tous les nouveaux états en même temps.
    bool aChange = false;
    for (int l = 0; l < nbLignes; ++l) {
        for (int c = 0; c < nbColonnes; ++c) {
            if (cellules[l][c]->appliquerEtatSuivant()) {
                aChange = true;
            }
        }
    }
    return aChange;
}

bool Grille::operator==(const Grille& autre) const {
    if (nbLignes != autre.nbLignes || nbColonnes != autre.nbColonnes) {
        return false;
    }
    for (int l = 0; l < nbLignes; ++l) {
        for (int c = 0; c < nbColonnes; ++c) {
            const Cellule& a = *cellules[l][c];
            const Cellule& b = *autre.cellules[l][c];
            if (a.estVivante() != b.estVivante() || a.estObstacle() != b.estObstacle()) {
                return false;
            }
        }
    }
    return true;
}

bool Grille::operator!=(const Grille& autre) const {
    return !(*this == autre);
}
