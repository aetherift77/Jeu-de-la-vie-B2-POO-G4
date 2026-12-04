#include "extensions/obstacles/ExtensionObstacles.h"

#include "extensions/RegistreExtensions.h"
#include "extensions/obstacles/CelluleObstacle.h"
#include "metier/EtatMort.h"
#include "metier/EtatVivant.h"

#include <memory>

namespace {
// Inscription automatique dans le registre au démarrage du programme.
const EnregistrementExtension<ExtensionObstacles> inscription;
}  // namespace

std::string ExtensionObstacles::option() const {
    return "--obstacles";
}

std::string ExtensionObstacles::description() const {
    return "cellules obstacles qui ne changent jamais (codes 2 = obstacle mort, 3 = obstacle vivant)";
}

void ExtensionObstacles::configurer(ContexteExtensions& contexte) const {
    contexte.fabrique.enregistrer(CelluleObstacle::CODE_MORT, [] {
        return std::make_unique<CelluleObstacle>(std::make_unique<EtatMort>());
    });
    contexte.fabrique.enregistrer(CelluleObstacle::CODE_VIVANT, [] {
        return std::make_unique<CelluleObstacle>(std::make_unique<EtatVivant>());
    });
}
