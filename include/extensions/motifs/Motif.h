#ifndef MOTIF_H
#define MOTIF_H

#include <string>
#include <utility>
#include <vector>

class Simulation;

// [Extension --motifs]
// Construction pré-programmée (glider, canon...) que l'on pose dans la grille
// au clavier, en mode graphique.
class Motif {
public:
    // dessin : une chaîne par ligne, '1' (ou '#') = cellule vivante, autre = vide.
    // Lève std::invalid_argument si le dessin ne contient aucune cellule vivante.
    Motif(std::string nom, char touche, const std::vector<std::string>& dessin);

    const std::string& getNom() const;
    char getTouche() const;
    // Positions des cellules vivantes, relatives au coin haut-gauche du motif.
    const std::vector<std::pair<int, int>>& getCellules() const;
    int getHauteur() const;
    int getLargeur() const;

    // Pose le motif centré sur (ligne, colonne). Les cases qui sortent de la
    // grille sont ignorées ; les obstacles éventuels ne sont pas écrasés.
    void placer(Simulation& simulation, int ligne, int colonne) const;

private:
    std::string nom;
    char touche;
    std::vector<std::pair<int, int>> cellulesVivantes;
    int hauteur = 0;
    int largeur = 0;
};

#endif
