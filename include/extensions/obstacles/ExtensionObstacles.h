#ifndef EXTENSION_OBSTACLES_H
#define EXTENSION_OBSTACLES_H

#include "extensions/Extension.h"

// [Extension --obstacles]
// Ajoute les codes '2' (obstacle mort) et '3' (obstacle vivant) aux fichiers.
// Sans cette option, un fichier qui contient 2 ou 3 est refusé.
class ExtensionObstacles : public Extension {
public:
    std::string option() const override;
    std::string description() const override;
    void configurer(ContexteExtensions& contexte) const override;
};

#endif
