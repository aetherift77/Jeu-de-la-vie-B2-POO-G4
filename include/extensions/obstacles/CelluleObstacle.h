#ifndef CELLULE_OBSTACLE_H
#define CELLULE_OBSTACLE_H

#include "metier/Cellule.h"

#include <memory>

// [Extension --obstacles]
// Cellule dont l'état ne change jamais. Un obstacle vivant compte comme une
// voisine vivante pour les autres cellules ; un obstacle mort ne compte pas.
// Codes dans les fichiers : '2' = obstacle mort, '3' = obstacle vivant.
class CelluleObstacle : public Cellule {
public:
    static const char CODE_MORT = '2';
    static const char CODE_VIVANT = '3';

    explicit CelluleObstacle(std::unique_ptr<EtatCellule> etatFixe);

    // Ne prépare aucun changement : appliquerEtatSuivant() n'aura rien à faire.
    void preparerEtatSuivant(const Regle& regle, int nbVoisines) override;
    bool estObstacle() const override;
    char versCaractere() const override;
};

#endif
