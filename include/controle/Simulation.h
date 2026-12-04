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

    // Vrai si le nombre maximal d'itérations est atteint, ou si la grille est stable
    // (sauf si l'arrêt sur stabilité a été désactivé).
    bool estTerminee() const;

    // true par défaut. Une extension peut le désactiver : par exemple, avec les motifs,
    // l'utilisateur peut relancer une grille stable en y ajoutant des cellules.
    void setArretSurStabilite(bool actif);

    // Accès pour les vues et les extensions, entre deux itérations.
    const Grille& getGrille() const;
    void placerCellule(int l, int c, std::unique_ptr<Cellule> cellule);

private:
    Jeu jeu;
    std::unique_ptr<IVue> vue;
    int nbIterationsMax;
    int delaiMs = 0;
    bool enPause = false;
    bool unPasDemande = false;
    bool arretSurStabilite = true;
};

#endif
