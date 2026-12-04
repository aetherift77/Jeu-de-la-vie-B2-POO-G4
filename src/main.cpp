#include "controle/Simulation.h"
#include "extensions/ContexteExtensions.h"
#include "extensions/RegistreExtensions.h"
#include "ihm/VueConsole.h"
#include "ihm/VueGraphique.h"
#include "io/GestionnaireFichier.h"
#include "metier/Jeu.h"
#include "metier/RegleConway.h"

#include <sys/ioctl.h>  // ioctl : taille de la fenêtre du terminal
#include <unistd.h>     // isatty : la sortie est-elle un terminal ?

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

const int NB_ITERATIONS_PAR_DEFAUT = 100;
const int DELAI_ANIMATION_PAR_DEFAUT_MS = 150;
const int DELAI_GRAPHIQUE_PAR_DEFAUT_MS = 100;

void afficherUsage(const std::string& programme) {
    std::cerr << "Usage : " << programme << " <fichier> [mode] [nbIterations] [delaiMs] [--extension...]\n"
              << "  fichier       grille de départ, ex. exemples/glider.txt\n"
              << "  mode          console (par défaut) ou graphique\n"
              << "  nbIterations  entier > 0, " << NB_ITERATIONS_PAR_DEFAUT << " par défaut\n"
              << "  delaiMs       pause entre deux itérations, en ms\n"
              << "                (graphique : 100 par défaut ; console animée : 150 ; sinon 0)\n"
              << "Exemples : " << programme << " exemples/glider.txt console 4\n"
              << "           " << programme << " exemples/glider.txt graphique 500 50\n"
              << "En mode graphique : Espace = pause, Haut/Bas = vitesse, N = pas à pas, Echap = quitter\n";

    std::vector<const Extension*> extensions = RegistreExtensions::toutes();
    std::cerr << "Extensions (désactivées par défaut ; ajouter leur option à la fin de la commande) :";
    if (extensions.empty()) {
        std::cerr << " aucune n'est installée\n";
    } else {
        std::cerr << "\n";
        for (const Extension* extension : extensions) {
            std::cerr << "  " << extension->option() << "  " << extension->description() << "\n";
        }
    }
}

// Arguments séparés en deux : les positionnels (fichier, mode, nbIterations, delaiMs)
// et les options d'extension, qui commencent par "--".
struct Arguments {
    std::vector<std::string> positionnels;
    std::vector<const Extension*> extensions;
};

Arguments separerArguments(int argc, char* argv[]) {
    Arguments arguments;
    for (int i = 1; i < argc; ++i) {
        std::string argument = argv[i];
        if (argument.compare(0, 2, "--") != 0) {
            arguments.positionnels.push_back(argument);
            continue;
        }
        const Extension* extension = RegistreExtensions::trouver(argument);
        if (extension == nullptr) {
            throw std::invalid_argument("extension inconnue : " + argument);
        }
        bool dejaActive = false;
        for (const Extension* active : arguments.extensions) {
            dejaActive = dejaActive || (active == extension);
        }
        if (!dejaActive) {
            arguments.extensions.push_back(extension);
        }
    }
    return arguments;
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
// redirection vers un fichier) et si la grille tient dans sa fenêtre actuelle.
// Chaque case prend 2 caractères ("# "), et il faut 2 lignes de plus pour le texte.
bool consolePeutAnimer(const Grille& grille) {
    if (!isatty(STDOUT_FILENO)) {
        return false;
    }
    winsize taille{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &taille) != 0 || taille.ws_row == 0 || taille.ws_col == 0) {
        return false;  // taille inconnue : on ne prend pas le risque de mélanger l'affichage
    }
    return grille.getNbLignes() + 2 <= taille.ws_row && 2 * grille.getNbColonnes() <= taille.ws_col;
}

// Crée la vue demandée. C'est le seul endroit du programme qui connaît
// les vues concrètes : Simulation ne manipule que l'interface IVue.
std::unique_ptr<IVue> creerVue(const std::string& mode, const std::string& cheminEntree,
                               const GestionnaireFichier& gestionnaire, const Grille& grille,
                               bool animationConsole, const ContexteExtensions& contexte) {
    if (mode == "graphique") {
        int taille = VueGraphique::tailleCelluleConseillee(grille.getNbLignes(), grille.getNbColonnes());
        auto vue = std::make_unique<VueGraphique>(grille.getNbLignes(), grille.getNbColonnes(), taille);
        for (const ActionClavier& action : contexte.actionsClavier) {
            vue->ajouterActionClavier(action);
            std::cout << "  Touche " << action.touche << " : " << action.description << "\n";
        }
        return vue;
    }
    // Console : une sortie par itération dans <nom_du_fichier>_out/.
    std::string dossier = GestionnaireFichier::creerDossierSortie(cheminEntree);
    return std::make_unique<VueConsole>(dossier, gestionnaire, animationConsole);
}

void lancerSimulation(const std::string& cheminEntree, const std::string& mode, int nbIterations,
                      int delaiDemande, const std::vector<const Extension*>& extensions) {
    // 1. Configuration par défaut, puis chaque extension active la modifie.
    ContexteExtensions contexte;
    contexte.mode = mode;
    for (const Extension* extension : extensions) {
        std::cout << "Extension active : " << extension->option() << " (" << extension->description() << ")\n";
        extension->configurer(contexte);
    }

    // 2. Chargement de la grille avec les types de cellules et de grille choisis.
    GestionnaireFichier gestionnaire(contexte.fabrique, contexte.createurGrille);
    std::unique_ptr<Grille> grille = gestionnaire.chargerGrille(cheminEntree);
    std::cout << "Grille chargée : " << grille->getNbLignes() << " x " << grille->getNbColonnes() << "\n";

    bool animation = (mode == "console") && consolePeutAnimer(*grille);
    std::unique_ptr<IVue> vue = creerVue(mode, cheminEntree, gestionnaire, *grille, animation, contexte);

    Jeu jeu(std::move(grille), std::make_unique<RegleConway>());
    Simulation simulation(std::move(jeu), std::move(vue), nbIterations);
    simulation.setArretSurStabilite(contexte.arretSurStabilite);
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

    Arguments arguments;
    try {
        arguments = separerArguments(argc, argv);
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        afficherUsage(programme);
        return 1;
    }
    const std::vector<std::string>& pos = arguments.positionnels;
    if (pos.empty() || pos.size() > 4) {
        afficherUsage(programme);
        return 1;
    }

    std::string chemin = pos[0];
    std::string mode = (pos.size() >= 2) ? pos[1] : "console";

    try {
        int nbIterations = (pos.size() >= 3) ? lireNbIterations(pos[2]) : NB_ITERATIONS_PAR_DEFAUT;
        int delai = (pos.size() >= 4) ? lireDelai(pos[3]) : -1;  // -1 = valeur par défaut du mode

        if (mode == "console" || mode == "graphique") {
            lancerSimulation(chemin, mode, nbIterations, delai, arguments.extensions);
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
