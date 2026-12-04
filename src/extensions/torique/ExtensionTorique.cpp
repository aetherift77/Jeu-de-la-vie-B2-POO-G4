#include "extensions/torique/ExtensionTorique.h"

#include "extensions/RegistreExtensions.h"
#include "extensions/torique/GrilleTorique.h"

#include <memory>

namespace {
// Inscription automatique dans le registre au démarrage du programme.
const EnregistrementExtension<ExtensionTorique> inscription;
}  // namespace

std::string ExtensionTorique::option() const {
    return "--torique";
}

std::string ExtensionTorique::description() const {
    return "grille torique : les bords opposes se touchent";
}

void ExtensionTorique::configurer(ContexteExtensions& contexte) const {
    contexte.createurGrille = [](int nbLignes, int nbColonnes) {
        return std::make_unique<GrilleTorique>(nbLignes, nbColonnes);
    };
}
