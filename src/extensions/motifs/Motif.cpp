#include "extensions/motifs/Motif.h"

#include "controle/Simulation.h"
#include "metier/EtatVivant.h"

#include <algorithm>
#include <memory>
#include <stdexcept>

Motif::Motif(std::string n, char t, const std::vector<std::string>& dessin) : nom(std::move(n)), touche(t) {
    for (int l = 0; l < static_cast<int>(dessin.size()); ++l) {
        for (int c = 0; c < static_cast<int>(dessin[l].size()); ++c) {
            if (dessin[l][c] == '1' || dessin[l][c] == '#') {
                cellulesVivantes.emplace_back(l, c);
                hauteur = std::max(hauteur, l + 1);
                largeur = std::max(largeur, c + 1);
            }
        }
    }
    if (cellulesVivantes.empty()) {
        throw std::invalid_argument("le motif \"" + nom + "\" ne contient aucune cellule vivante");
    }
}

const std::string& Motif::getNom() const {
    return nom;
}

char Motif::getTouche() const {
    return touche;
}

const std::vector<std::pair<int, int>>& Motif::getCellules() const {
    return cellulesVivantes;
}

int Motif::getHauteur() const {
    return hauteur;
}

int Motif::getLargeur() const {
    return largeur;
}

void Motif::placer(Simulation& simulation, int ligne, int colonne) const {
    const Grille& grille = simulation.getGrille();
    const int haut = ligne - hauteur / 2;   // coin haut-gauche pour centrer le motif
    const int gauche = colonne - largeur / 2;

    for (const auto& position : cellulesVivantes) {
        int l = haut + position.first;
        int c = gauche + position.second;
        bool dansLaGrille = l >= 0 && l < grille.getNbLignes() && c >= 0 && c < grille.getNbColonnes();
        if (!dansLaGrille || grille.getCellule(l, c).estObstacle()) {
            continue;
        }
        simulation.placerCellule(l, c, std::make_unique<Cellule>(std::make_unique<EtatVivant>()));
    }
}
