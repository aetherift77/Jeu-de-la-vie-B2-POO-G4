#ifndef IVUE_H
#define IVUE_H

class Jeu;
class Simulation;  // déclaration anticipée : Simulation.h inclut déjà ce fichier

// Interface commune à toutes les vues (console, graphique).
// La Simulation ne connaît que cette interface : elle ne sait pas
// quelle vue est utilisée (principe d'inversion des dépendances).
class IVue {
public:
    virtual ~IVue() = default;

    // Montre l'état du jeu. Appelée avant la première itération, puis après chacune.
    virtual void afficher(const Jeu& jeu) = 0;
    // Traite les actions de l'utilisateur (clavier, fermeture de fenêtre...).
    virtual void gererEvenements(Simulation& simulation) = 0;
    // false quand l'utilisateur a fermé la vue : la simulation s'arrête.
    virtual bool estOuverte() const = 0;
    // Appelée une fois à la fin de la simulation (bilan, attente de fermeture...).
    virtual void terminer(const Jeu& jeu) = 0;
};

#endif
