#ifndef ETAT_MORT_H
#define ETAT_MORT_H

#include "metier/EtatCellule.h"

class EtatMort : public EtatCellule {
public:
    bool estVivante() const override;
    char versCaractere() const override;
    std::unique_ptr<EtatCellule> cloner() const override;
};

#endif
