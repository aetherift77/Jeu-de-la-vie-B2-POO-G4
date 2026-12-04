#ifndef GRILLE_TORIQUE_H
#define GRILLE_TORIQUE_H

#include "metier/Grille.h"

// [Extension --torique]
// Grille dont les bords se touchent : la colonne de droite est voisine de la
// colonne de gauche, et la ligne du bas de la ligne du haut (comme un tore).
// Seul le comptage des voisines change : tout le reste vient de Grille.
class GrilleTorique : public Grille {
public:
    GrilleTorique(int nbLignes, int nbColonnes);

    int compterVoisinesVivantes(int l, int c) const override;
};

#endif
