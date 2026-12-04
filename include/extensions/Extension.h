#ifndef EXTENSION_H
#define EXTENSION_H

#include "extensions/ContexteExtensions.h"

#include <string>

// Interface commune à toutes les extensions (bonus de l'énoncé).
//
// Une extension n'est jamais active par défaut : l'utilisateur l'active en ajoutant
// son option à la ligne de commande, par exemple :
//   ./jeu_de_la_vie exemples/glider.txt graphique --torique
//
// Chaque extension vit dans ses propres fichiers (include/extensions/<nom>/,
// src/extensions/<nom>/) et s'inscrit elle-même dans le RegistreExtensions.
// Ajouter ou retirer une extension ne demande donc de modifier aucun autre fichier.
class Extension {
public:
    virtual ~Extension() = default;

    // Option qui active l'extension, avec ses deux tirets : "--torique".
    virtual std::string option() const = 0;
    // Une phrase affichée dans l'aide du programme.
    virtual std::string description() const = 0;
    // Modifie la configuration du programme (types de cellules, type de grille,
    // touches du mode graphique...) avant le chargement de la grille.
    virtual void configurer(ContexteExtensions& contexte) const = 0;
};

#endif
