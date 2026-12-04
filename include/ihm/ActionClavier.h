#ifndef ACTION_CLAVIER_H
#define ACTION_CLAVIER_H

#include <functional>
#include <string>

class Simulation;

// Action supplémentaire déclenchée par une lettre en mode graphique.
// Les extensions en fournissent (ex. : poser un motif) ; VueGraphique les exécute
// sans savoir ce qu'elles font. ligne et colonne = case sous la souris
// (ou centre de la grille si la souris est hors de la fenêtre).
struct ActionClavier {
    char touche;  // lettre majuscule, 'A' à 'Z' (sauf 'N', réservée au pas à pas)
    std::string description;
    std::function<void(Simulation& simulation, int ligne, int colonne)> executer;
};

#endif
