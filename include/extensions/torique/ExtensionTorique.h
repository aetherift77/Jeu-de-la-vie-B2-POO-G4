#ifndef EXTENSION_TORIQUE_H
#define EXTENSION_TORIQUE_H

#include "extensions/Extension.h"

// [Extension --torique]
// Demande au gestionnaire de fichiers de créer une GrilleTorique au lieu d'une Grille.
class ExtensionTorique : public Extension {
public:
    std::string option() const override;
    std::string description() const override;
    void configurer(ContexteExtensions& contexte) const override;
};

#endif
