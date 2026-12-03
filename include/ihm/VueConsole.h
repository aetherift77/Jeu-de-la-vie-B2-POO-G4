#ifndef VUE_CONSOLE_H
#define VUE_CONSOLE_H

#include "ihm/IVue.h"
#include "io/GestionnaireFichier.h"

#include <iostream>
#include <string>

// Mode console exigé par l'énoncé : écrit chaque itération dans
// <dossierSortie>/iteration_<k>.txt.
//
// Si animation est vrai, la grille est aussi dessinée dans le terminal,
// toujours au même endroit, grâce aux séquences d'échappement ANSI :
//   "\033[2J" efface l'écran (une seule fois, au début) ;
//   "\033[H"  remet le curseur en haut à gauche (à chaque itération).
// Sans animation (sortie redirigée vers un fichier, grande grille),
// une ligne de texte par itération est affichée à la place.
class VueConsole : public IVue {
public:
    VueConsole(std::string dossierSortie, GestionnaireFichier gestionnaire, bool animation,
               std::ostream& sortie = std::cout);

    void afficher(const Jeu& jeu) override;
    void gererEvenements(Simulation& simulation) override;
    bool estOuverte() const override;
    void terminer(const Jeu& jeu) override;

private:
    void dessinerGrille(const Jeu& jeu);

    std::string dossierSortie;
    GestionnaireFichier gestionnaire;
    bool animation;
    bool ecranEfface = false;
    std::ostream& sortie;
};

#endif
