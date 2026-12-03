#include "metier/Cellule.h"

#include <stdexcept>
#include <utility>

Cellule::Cellule(std::unique_ptr<EtatCellule> etatInitial) : etat(std::move(etatInitial)) {
    if (!etat) {
        throw std::invalid_argument("une cellule doit avoir un état initial");
    }
}

bool Cellule::estVivante() const {
    return etat->estVivante();
}

void Cellule::preparerEtatSuivant(const Regle& regle, int nbVoisines) {
    // On ne modifie que etatSuivant : l'état actuel reste celui du temps t.
    etatSuivant = regle.calculerEtatSuivant(*etat, nbVoisines);
}

bool Cellule::appliquerEtatSuivant() {
    if (!etatSuivant) {
        return false;  // rien de préparé : rien ne change
    }
    bool aChange = (etat->estVivante() != etatSuivant->estVivante());
    etat = std::move(etatSuivant);  // etatSuivant redevient nul
    return aChange;
}

bool Cellule::estObstacle() const {
    return false;
}

char Cellule::versCaractere() const {
    return etat->versCaractere();
}
