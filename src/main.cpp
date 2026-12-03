#include "controle/Simulation.h"
#include "ihm/VueConsole.h"
#include "io/GestionnaireFichier.h"
#include "metier/Jeu.h"
#include "metier/RegleConway.h"

#include <unistd.h>  // isatty : la sortie est-elle un terminal ?

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

const int NB_ITERATIONS_PAR_DEFAUT = 100;
// Au-delà, la grille ne tient plus dans un terminal : pas d'animation.
const int ANIMATION_LIGNES_MAX = 60;
const int ANIMATION_COLONNES_MAX = 100;
const int DELAI_ANIMATION_PAR_DEFAUT_MS = 150;

void afficherUsage(const std::string& programme) {
    std::cerr << "Usage : " << programme << " <fichier> [mode] [nbIterations] [delaiMs]\n"
              << "  fichier       grille de départ, ex. exemples/glider.txt\n"
              << "  mode          console (par défaut) ou graphique\n"
              << "  nbIterations  entier > 0, " << NB_ITERATIONS_PAR_DEFAUT << " par défaut\n"
              << "  delaiMs       pause entre deux itérations, en ms (console animée : 150 par défaut)\n"
              << "Exemple : " << programme << " exemples/glider.txt console 4\n";
}

// Convertit le texte en entier strictement positif, sinon lève invalid_argument.
int lireNbIterations(const std::string& texte) {
    std::size_t lus = 0;
    int valeur = 0;
    try {
        valeur = std::stoi(texte, &lus);
    } catch (const std::exception&) {
        lus = 0;  // pas un nombre, ou nombre trop grand
    }
    if (lus != texte.size() || valeur <= 0) {
        throw std::invalid_argument("le nombre d'itérations doit être un entier strictement positif (lu : \""
                                    + texte + "\")");
    }
    return valeur;
}

// Convertit le texte en entier positif ou nul, sinon lève invalid_argument.
int lireDelai(const std::string& texte) {
    std::size_t lus = 0;
    int valeur = -1;
    try {
        valeur = std::stoi(texte, &lus);
    } catch (const std::exception&) {
        lus = 0;
    }
    if (lus != texte.size() || valeur < 0) {
        throw std::invalid_argument("le délai doit être un entier positif ou nul, en millisecondes (lu : \""
                                    + texte + "\")");
    }
    return valeur;
}

// Mode console : une sortie par itération dans <nom_du_fichier>_out/,
// et une animation dans le terminal quand c'est possible.
void lancerModeConsole(const std::string& cheminEntree, int nbIterations, int delaiDemande) {
    GestionnaireFichier gestionnaire;
    std::unique_ptr<Grille> grille = gestionnaire.chargerGrille(cheminEntree);
    std::cout << "Grille chargée : " << grille->getNbLignes() << " x " << grille->getNbColonnes() << "\n";

    // On anime seulement si la sortie est un vrai terminal (pas une redirection
    // vers un fichier) et si la grille y tient.
    bool animation = isatty(STDOUT_FILENO)
                     && grille->getNbLignes() <= ANIMATION_LIGNES_MAX
                     && grille->getNbColonnes() <= ANIMATION_COLONNES_MAX;

    std::string dossier = GestionnaireFichier::creerDossierSortie(cheminEntree);
    Jeu jeu(std::move(grille), std::make_unique<RegleConway>());
    auto vue = std::make_unique<VueConsole>(dossier, gestionnaire, animation);

    Simulation simulation(std::move(jeu), std::move(vue), nbIterations);
    if (delaiDemande >= 0) {
        simulation.setDelai(delaiDemande);
    } else if (animation) {
        simulation.setDelai(DELAI_ANIMATION_PAR_DEFAUT_MS);
    }
    simulation.lancer();
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string programme = argv[0];
    if (argc < 2 || argc > 5) {
        afficherUsage(programme);
        return 1;
    }

    std::string chemin = argv[1];
    std::string mode = (argc >= 3) ? argv[2] : "console";

    try {
        int nbIterations = (argc >= 4) ? lireNbIterations(argv[3]) : NB_ITERATIONS_PAR_DEFAUT;
        int delai = (argc >= 5) ? lireDelai(argv[4]) : -1;  // -1 = valeur par défaut du mode

        if (mode == "console") {
            lancerModeConsole(chemin, nbIterations, delai);
        } else if (mode == "graphique") {
            std::cerr << "Erreur : le mode graphique n'est pas encore disponible.\n";
            return 1;
        } else {
            std::cerr << "Erreur : mode inconnu \"" << mode << "\" (attendu : console ou graphique).\n";
            afficherUsage(programme);
            return 1;
        }
    } catch (const ErreurFichier& e) {
        std::cerr << "Erreur de fichier : " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
