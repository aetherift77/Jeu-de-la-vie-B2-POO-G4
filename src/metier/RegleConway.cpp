#include "metier/RegleConway.h"
#include "metier/EtatMort.h"
#include "metier/EtatVivant.h"

std::unique_ptr<EtatCellule> RegleConway::calculerEtatSuivant(const EtatCellule& etat,
                                                              int nbVoisines) const {
    bool vivanteEnsuite;
    if (etat.estVivante()) {
        vivanteEnsuite = (nbVoisines == 2 || nbVoisines == 3);  // survie
    } else {
        vivanteEnsuite = (nbVoisines == 3);                      // naissance
    }

    if (vivanteEnsuite) {
        return std::make_unique<EtatVivant>();
    }
    return std::make_unique<EtatMort>();
}
