#ifndef GRILLE_H
#define GRILLE_H

#include "metier/Cellule.h"
#include "metier/Regle.h"

#include <memory>
#include <vector>

class Grille {
public:
    // Crée une grille de cellules mortes.
    Grille(int nbLignes, int nbColonnes);
    virtual ~Grille() = default;

    int getNbLignes() const;
    int getNbColonnes() const;
    const Cellule& getCellule(int l, int c) const;
    void placerCellule(int l, int c, std::unique_ptr<Cellule> cellule);

    virtual int compterVoisinesVivantes(int l, int c) const;
    // Calcule la génération t+1 en deux passes. true si au moins une cellule a changé.
    bool calculerGenerationSuivante(const Regle& regle);

    bool operator==(const Grille& autre) const;
    bool operator!=(const Grille& autre) const;

protected:
    void verifierPosition(int l, int c) const;

    int nbLignes;
    int nbColonnes;
    std::vector<std::vector<std::unique_ptr<Cellule>>> cellules;
};

#endif
