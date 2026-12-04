#include "extensions/torique/GrilleTorique.h"

GrilleTorique::GrilleTorique(int lignes, int colonnes) : Grille(lignes, colonnes) {}

int GrilleTorique::compterVoisinesVivantes(int l, int c) const {
    int nb = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dl == 0 && dc == 0) {
                continue;  // on ne compte pas la cellule elle-même
            }
            // "+ nbLignes" évite un reste négatif quand on sort par le haut :
            // en C++, -1 % 5 vaut -1, alors que (-1 + 5) % 5 vaut bien 4.
            int nl = (l + dl + nbLignes) % nbLignes;
            int nc = (c + dc + nbColonnes) % nbColonnes;
            if (cellules[nl][nc]->estVivante()) {
                ++nb;
            }
        }
    }
    return nb;
}
