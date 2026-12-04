#include "extensions/motifs/ExtensionMotifs.h"

#include "extensions/RegistreExtensions.h"
#include "extensions/motifs/BibliothequeMotifs.h"

#include <iostream>

namespace {
// Inscription automatique dans le registre au démarrage du programme.
const EnregistrementExtension<ExtensionMotifs> inscription;
}  // namespace

std::string ExtensionMotifs::option() const {
    return "--motifs";
}

std::string ExtensionMotifs::description() const {
    return "mode graphique : poser des motifs pre-programmes au clavier, sous la souris";
}

void ExtensionMotifs::configurer(ContexteExtensions& contexte) const {
    if (contexte.mode != "graphique") {
        std::cerr << "Attention : --motifs n'agit qu'en mode graphique (option ignorée).\n";
        return;
    }
    // Une grille stable peut être relancée en y posant un motif : on ne s'arrête plus.
    contexte.arretSurStabilite = false;

    for (const Motif& motif : BibliothequeMotifs::tous()) {
        const Motif* m = &motif;  // les motifs vivent jusqu'à la fin du programme
        contexte.actionsClavier.push_back(
            {motif.getTouche(), "poser un " + motif.getNom(),
             [m](Simulation& simulation, int ligne, int colonne) { m->placer(simulation, ligne, colonne); }});
    }
}
