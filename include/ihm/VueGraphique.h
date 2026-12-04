#ifndef VUE_GRAPHIQUE_H
#define VUE_GRAPHIQUE_H

#include "ihm/ActionClavier.h"
#include "ihm/IVue.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

class Cellule;
class Grille;

// Mode graphique : affiche la grille dans une fenêtre SFML.
// C'est la seule classe du projet qui dépend de SFML.
//
// Clavier :
//   Espace       pause / reprise
//   Haut / Bas   plus rapide / plus lent (délai divisé ou multiplié par 2)
//   N            une itération (en pause)
//   Échap        quitter
//   autres lettres : actions ajoutées par les extensions (ajouterActionClavier)
// À la fin de la simulation (grille stable ou maximum atteint),
// la fenêtre reste ouverte sur la dernière grille jusqu'à sa fermeture.
class VueGraphique : public IVue {
public:
    VueGraphique(int nbLignes, int nbColonnes, int tailleCellule);

    void afficher(const Jeu& jeu) override;
    void gererEvenements(Simulation& simulation) override;
    bool estOuverte() const override;
    void terminer(const Jeu& jeu) override;

    // Ajoute une action sur une lettre (utilisé par les extensions).
    // Lève std::invalid_argument si la lettre n'est pas A-Z, est 'N' ou est déjà prise.
    void ajouterActionClavier(ActionClavier action);

    // Taille de case qui fait tenir la grille dans une fenêtre d'environ 800 px
    // (entre 1 et 20 px). Utilisé par main pour construire la vue.
    static int tailleCelluleConseillee(int nbLignes, int nbColonnes);

private:
    void dessiner(const Grille& grille);
    void mettreAJourTitre(const std::string& etat);
    bool executerActionClavier(char touche, Simulation& simulation);
    sf::Color couleur(const Cellule& cellule) const;

    sf::RenderWindow fenetre;
    int tailleCellule;
    sf::VertexArray sommets;  // toutes les cases en un seul appel de dessin
    std::vector<ActionClavier> actionsClavier;

    // Dernières informations connues, pour le titre de la fenêtre.
    int iteration = 0;
    int delaiMs = 0;
    bool enPause = false;
};

#endif
