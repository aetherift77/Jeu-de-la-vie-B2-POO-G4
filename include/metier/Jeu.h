#ifndef JEU_H
#define JEU_H

#include "metier/Grille.h"
#include "metier/Regle.h"

#include <memory>

class Jeu {
public:
    Jeu(std::unique_ptr<Grille> grille, std::unique_ptr<Regle> regle);

    bool iterer();
    void executer(int nbIterations);

    bool estStable() const;
    int getIteration() const;
    const Grille& getGrille() const;

private:
    std::unique_ptr<Grille> grille;
    std::unique_ptr<Regle> regle;
    int iteration;
    bool stable;
};

#endif
