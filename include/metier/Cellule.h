#ifndef CELLULE_H
#define CELLULE_H

#include "metier/EtatCellule.h"
#include "metier/Regle.h"

#include <memory>

class Cellule {
public:
    explicit Cellule(std::unique_ptr<EtatCellule> etatInitial);
    virtual ~Cellule() = default;

    bool estVivante() const;
    virtual void preparerEtatSuivant(const Regle& regle, int nbVoisines);
    bool appliquerEtatSuivant();
    virtual bool estObstacle() const;
    // Caractère qui représente la cellule dans les fichiers ('0', '1', ...).
    // Virtuelle : un nouveau type de cellule peut choisir son propre code.
    virtual char versCaractere() const;

protected:
    std::unique_ptr<EtatCellule> etat;
    std::unique_ptr<EtatCellule> etatSuivant;
};

#endif
