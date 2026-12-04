#ifndef EXTENSION_MOTIFS_H
#define EXTENSION_MOTIFS_H

#include "extensions/Extension.h"

// [Extension --motifs]
// En mode graphique : une touche par motif (voir BibliothequeMotifs) pose le motif
// sous la souris. La simulation ne s'arrête plus quand la grille est stable, pour
// pouvoir la relancer en ajoutant des motifs. Sans effet en mode console.
class ExtensionMotifs : public Extension {
public:
    std::string option() const override;
    std::string description() const override;
    void configurer(ContexteExtensions& contexte) const override;
};

#endif
