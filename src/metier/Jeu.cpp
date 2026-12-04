#include "metier/Jeu.h"

#include <stdexcept>
#include <utility>

Jeu::Jeu(std::unique_ptr<Grille> g, std::unique_ptr<Regle> r)
    : grille(std::move(g)), regle(std::move(r)), iteration(0), stable(false) {
    if (!grille || !regle) {
        throw std::invalid_argument("le jeu a besoin d'une grille et d'une règle");
    }
}

bool Jeu::iterer() {
    bool grilleModifiee = grille->calculerGenerationSuivante(*regle);
    ++iteration;
    stable = !grilleModifiee;
    return grilleModifiee;
}

void Jeu::placerCellule(int l, int c, std::unique_ptr<Cellule> cellule) {
    grille->placerCellule(l, c, std::move(cellule));
    stable = false;
}

void Jeu::executer(int nbIterations) {
    for (int i = 0; i < nbIterations && !stable; ++i) {
        iterer();
    }
}

bool Jeu::estStable() const {
    return stable;
}

int Jeu::getIteration() const {
    return iteration;
}

const Grille& Jeu::getGrille() const {
    return *grille;
}
