#ifndef BIBLIOTHEQUE_MOTIFS_H
#define BIBLIOTHEQUE_MOTIFS_H

#include "extensions/motifs/Motif.h"

#include <vector>

// [Extension --motifs]
// Les motifs disponibles et leur touche :
//   G glider, B blinker, V vaisseau léger, P pulsar, R R-pentomino, C canon de Gosper.
class BibliothequeMotifs {
public:
    static const std::vector<Motif>& tous();
};

#endif
