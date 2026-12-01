#ifndef CELLULE_H
#define CELLULE_H

#include "EtatCellule.h"
#include "Regle.h"

#include <memory>

class Cellule {
public:
    explicit Cellule(std::unique_ptr<EtatCellule> etatInitial);
    virtual ~Cellule() = default;

    bool estVivante() const;
    virtual void preparerEtatSuivant(const Regle& regle, int nbVoisines);
    bool appliquerEtatSuivant();
    virtual bool estObstacle() const;

protected:
    std::unique_ptr<EtatCellule> etat;
    std::unique_ptr<EtatCellule> etatSuivant;
};

#endif
