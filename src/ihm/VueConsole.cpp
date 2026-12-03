#include "ihm/VueConsole.h"

#include "metier/Jeu.h"

#include <utility>

namespace {
const char* const EFFACER_ECRAN = "\033[2J";
const char* const CURSEUR_EN_HAUT = "\033[H";
const char* const EFFACER_FIN_DE_LIGNE = "\033[K";
}  // namespace

VueConsole::VueConsole(std::string dossier, GestionnaireFichier g, bool avecAnimation,
                       std::ostream& flux)
    : dossierSortie(std::move(dossier)), gestionnaire(std::move(g)), animation(avecAnimation),
      sortie(flux) {}

void VueConsole::afficher(const Jeu& jeu) {
    const int iteration = jeu.getIteration();

    // 1. Ce que demande l'énoncé : un fichier par itération (pas pour l'état initial).
    std::string chemin;
    if (iteration > 0) {
        chemin = dossierSortie + "/iteration_" + std::to_string(iteration) + ".txt";
        gestionnaire.sauvegarderGrille(jeu.getGrille(), chemin);
    }

    // 2. Ce que voit l'utilisateur.
    if (animation) {
        dessinerGrille(jeu);
    } else if (iteration > 0) {
        sortie << "  itération " << iteration << " -> " << chemin << "\n";
    }

    if (jeu.estStable()) {
        sortie << "Grille stable à l'itération " << iteration << " : arrêt.\n";
    }
}

void VueConsole::dessinerGrille(const Jeu& jeu) {
    if (!ecranEfface) {
        sortie << EFFACER_ECRAN;
        ecranEfface = true;
    }
    sortie << CURSEUR_EN_HAUT;

    const Grille& grille = jeu.getGrille();
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            const Cellule& cellule = grille.getCellule(l, c);
            char symbole;
            if (cellule.estObstacle()) {
                symbole = cellule.versCaractere();  // un type spécial garde son propre code
            } else {
                symbole = cellule.estVivante() ? '#' : '.';
            }
            sortie << symbole << ' ';
        }
        sortie << "\n";
    }
    sortie << "Itération " << jeu.getIteration() << EFFACER_FIN_DE_LIGNE << "\n";
    sortie.flush();  // sinon l'image peut rester dans le tampon pendant la pause
}

void VueConsole::gererEvenements(Simulation&) {
    // Pas d'interaction en mode console.
}

bool VueConsole::estOuverte() const {
    return true;  // la console ne se « ferme » pas : seule la simulation décide de l'arrêt
}

void VueConsole::terminer(const Jeu& jeu) {
    sortie << jeu.getIteration() << " itération(s) écrite(s) dans " << dossierSortie << "/\n";
}
