#ifndef SIMULATION_H
#define SIMULATION_H

#include "ihm/IVue.h"
#include "metier/Jeu.h"

#include <memory>

// Le chef d'orchestre : fait avancer le Jeu et prévient la vue à chaque itération.
// Il ne sait pas si la vue est une console ou une fenêtre : il ne connaît que IVue.
class Simulation {
public:
    // Lève std::invalid_argument si la vue est nulle ou si nbIterationsMax <= 0.
    Simulation(Jeu jeu, std::unique_ptr<IVue> vue, int nbIterationsMax);

    // Boucle principale : jusqu'à nbIterationsMax, grille stable, ou vue fermée.
    void lancer();

    // Pause entre deux itérations, en millisecondes (0 = aucune).
    void setDelai(int ms);
    int getDelai() const;

    // Vrai si la grille est stable ou si le nombre maximal d'itérations est atteint.
    bool estTerminee() const;

private:
    Jeu jeu;
    std::unique_ptr<IVue> vue;
    int nbIterationsMax;
    int delaiMs = 0;
};

#endif
