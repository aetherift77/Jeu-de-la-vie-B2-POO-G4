#ifndef ETAT_CELLULE_H
#define ETAT_CELLULE_H

#include <memory>

// Classe abstraite : hiérarchie polymorphe exigée par l'énoncé
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    virtual bool estVivante() const = 0;
    virtual char versCaractere() const = 0;
    virtual std::unique_ptr<EtatCellule> cloner() const = 0;
};

#endif
