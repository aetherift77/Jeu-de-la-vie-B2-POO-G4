#ifndef CONTEXTE_EXTENSIONS_H
#define CONTEXTE_EXTENSIONS_H

#include "ihm/ActionClavier.h"
#include "io/GestionnaireFichier.h"
#include "metier/FabriqueCellule.h"

#include <string>
#include <vector>

// Tout ce qu'une extension a le droit de régler. main remplit les valeurs par
// défaut, passe le contexte à chaque extension active, puis s'en sert pour
// construire le gestionnaire de fichiers, la vue et la simulation.
struct ContexteExtensions {
    // "console" ou "graphique" : une extension peut ne fonctionner que dans un mode.
    std::string mode;

    // Codes de cellule acceptés dans les fichiers (0 et 1 au départ).
    FabriqueCellule fabrique;

    // Classe de grille à créer au chargement (nullptr = Grille classique).
    GestionnaireFichier::CreateurGrille createurGrille;

    // Arrêter la simulation quand la grille est stable (oui par défaut).
    bool arretSurStabilite = true;

    // Touches supplémentaires du mode graphique.
    std::vector<ActionClavier> actionsClavier;
};

#endif
