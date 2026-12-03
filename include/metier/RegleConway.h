#ifndef REGLE_CONWAY_H
#define REGLE_CONWAY_H

#include "metier/Regle.h"

class RegleConway : public Regle {
public:
    std::unique_ptr<EtatCellule> calculerEtatSuivant(const EtatCellule& etat,
                                                     int nbVoisines) const override;
};

#endif
