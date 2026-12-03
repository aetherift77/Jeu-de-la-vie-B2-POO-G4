#ifndef ETAT_VIVANT_H
#define ETAT_VIVANT_H

#include "metier/EtatCellule.h"

class EtatVivant : public EtatCellule {
public:
    bool estVivante() const override;
    char versCaractere() const override;
    std::unique_ptr<EtatCellule> cloner() const override;
};

#endif
