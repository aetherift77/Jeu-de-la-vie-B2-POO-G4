#ifndef SIMULATION_H
#define SIMULATION_H

#include "ihm/IVue.h"
#include "metier/Jeu.h"

#include <memory>

// Le chef d'orchestre : fait avancer le Jeu et prévient la vue à chaque itération.
// Il ne sait pas si la vue est une console ou une fenêtre : il ne connaît que IVue.
// Les vues interactives (graphique) le pilotent via setDelai(), basculerPause()
// et demanderUnPas(), appelées depuis IVue::gererEvenements().
class Simulation {
public:
    // Lève std::invalid_argument si la vue est nulle ou si nbIterationsMax <= 0.
    Simulation(Jeu jeu, std::unique_ptr<IVue> vue, int nbIterationsMax);

    // Boucle principale : jusqu'à nbIterationsMax, grille stable, ou vue fermée.
    void lancer();

    // Pause entre deux itérations, en millisecondes (0 = aucune).
    // Lève std::invalid_argument si ms est négatif.
    void setDelai(int ms);
    int getDelai() const;

    // Met en pause ou relance la simulation.
    void basculerPause();
    bool estEnPause() const;
    // En pause : calcule une seule itération au prochain tour de boucle.
    void demanderUnPas();

    // Vrai si la grille est stable ou si le nombre maximal d'itérations est atteint.
    bool estTerminee() const;

private:
    Jeu jeu;
    std::unique_ptr<IVue> vue;
    int nbIterationsMax;
    int delaiMs = 0;
    bool enPause = false;
    bool unPasDemande = false;
};

#endif
