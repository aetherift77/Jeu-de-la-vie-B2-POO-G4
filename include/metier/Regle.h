#ifndef REGLE_H
#define REGLE_H

#include "metier/EtatCellule.h"

#include <memory>

class Regle {
public:
    virtual ~Regle() = default;
    virtual std::unique_ptr<EtatCellule> calculerEtatSuivant(const EtatCellule& etat,
                                                             int nbVoisines) const = 0;
};

#endif
