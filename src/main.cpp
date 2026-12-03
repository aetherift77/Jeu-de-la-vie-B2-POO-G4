#include "controle/Simulation.h"
#include "ihm/VueConsole.h"
#include "ihm/VueGraphique.h"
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
const int DELAI_GRAPHIQUE_PAR_DEFAUT_MS = 100;

void afficherUsage(const std::string& programme) {
    std::cerr << "Usage : " << programme << " <fichier> [mode] [nbIterations] [delaiMs]\n"
              << "  fichier       grille de départ, ex. exemples/glider.txt\n"
              << "  mode          console (par défaut) ou graphique\n"
              << "  nbIterations  entier > 0, " << NB_ITERATIONS_PAR_DEFAUT << " par défaut\n"
              << "  delaiMs       pause entre deux itérations, en ms\n"
              << "                (graphique : 100 par défaut ; console animée : 150 ; sinon 0)\n"
              << "Exemples : " << programme << " exemples/glider.txt console 4\n"
              << "           " << programme << " exemples/glider.txt graphique 500 50\n"
              << "En mode graphique : Espace = pause, Haut/Bas = vitesse, N = pas à pas, Echap = quitter\n";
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

// Animation console : seulement si la sortie est un vrai terminal (pas une
// redirection vers un fichier) et si la grille y tient.
bool consolePeutAnimer(const Grille& grille) {
    return isatty(STDOUT_FILENO)
           && grille.getNbLignes() <= ANIMATION_LIGNES_MAX
           && grille.getNbColonnes() <= ANIMATION_COLONNES_MAX;
}

// Crée la vue demandée. C'est le seul endroit du programme qui connaît
// les vues concrètes : Simulation ne manipule que l'interface IVue.
std::unique_ptr<IVue> creerVue(const std::string& mode, const std::string& cheminEntree,
                               const GestionnaireFichier& gestionnaire, const Grille& grille,
                               bool animationConsole) {
    if (mode == "graphique") {
        int taille = VueGraphique::tailleCelluleConseillee(grille.getNbLignes(), grille.getNbColonnes());
        return std::make_unique<VueGraphique>(grille.getNbLignes(), grille.getNbColonnes(), taille);
    }
    // Console : une sortie par itération dans <nom_du_fichier>_out/.
    std::string dossier = GestionnaireFichier::creerDossierSortie(cheminEntree);
    return std::make_unique<VueConsole>(dossier, gestionnaire, animationConsole);
}

void lancerSimulation(const std::string& cheminEntree, const std::string& mode,
                      int nbIterations, int delaiDemande) {
    GestionnaireFichier gestionnaire;
    std::unique_ptr<Grille> grille = gestionnaire.chargerGrille(cheminEntree);
    std::cout << "Grille chargée : " << grille->getNbLignes() << " x " << grille->getNbColonnes() << "\n";

    bool animation = (mode == "console") && consolePeutAnimer(*grille);
    std::unique_ptr<IVue> vue = creerVue(mode, cheminEntree, gestionnaire, *grille, animation);

    Jeu jeu(std::move(grille), std::make_unique<RegleConway>());
    Simulation simulation(std::move(jeu), std::move(vue), nbIterations);
    if (delaiDemande >= 0) {
        simulation.setDelai(delaiDemande);
    } else if (mode == "graphique") {
        simulation.setDelai(DELAI_GRAPHIQUE_PAR_DEFAUT_MS);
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

        if (mode == "console" || mode == "graphique") {
            lancerSimulation(chemin, mode, nbIterations, delai);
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
