#include "io/GestionnaireFichier.h"
#include "metier/Jeu.h"
#include "metier/RegleConway.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

const int NB_ITERATIONS_PAR_DEFAUT = 100;

void afficherUsage(const std::string& programme) {
    std::cerr << "Usage : " << programme << " <fichier> [mode] [nbIterations]\n"
              << "  fichier       grille de départ, ex. exemples/glider.txt\n"
              << "  mode          console (par défaut) ou graphique\n"
              << "  nbIterations  entier > 0, " << NB_ITERATIONS_PAR_DEFAUT << " par défaut\n"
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

// Mode console : une sortie par itération dans <nom_du_fichier>_out/.
void lancerModeConsole(const std::string& cheminEntree, int nbIterations) {
    std::unique_ptr<Grille> grille = GestionnaireFichier::chargerGrille(cheminEntree);
    std::cout << "Grille chargée : " << grille->getNbLignes() << " x " << grille->getNbColonnes() << "\n";

    std::string dossier = GestionnaireFichier::creerDossierSortie(cheminEntree);
    Jeu jeu(std::move(grille), std::make_unique<RegleConway>());

    for (int i = 1; i <= nbIterations; ++i) {
        jeu.iterer();
        std::string sortie = dossier + "/iteration_" + std::to_string(i) + ".txt";
        GestionnaireFichier::sauvegarderGrille(jeu.getGrille(), sortie);
        std::cout << "  itération " << i << " -> " << sortie << "\n";

        if (jeu.estStable()) {
            std::cout << "Grille stable à l'itération " << i << " : arrêt.\n";
            break;
        }
    }
    std::cout << jeu.getIteration() << " itération(s) écrite(s) dans " << dossier << "/\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string programme = argv[0];
    if (argc < 2 || argc > 4) {
        afficherUsage(programme);
        return 1;
    }

    std::string chemin = argv[1];
    std::string mode = (argc >= 3) ? argv[2] : "console";

    try {
        int nbIterations = (argc >= 4) ? lireNbIterations(argv[3]) : NB_ITERATIONS_PAR_DEFAUT;

        if (mode == "console") {
            lancerModeConsole(chemin, nbIterations);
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
