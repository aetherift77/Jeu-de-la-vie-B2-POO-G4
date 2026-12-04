// Tests de l'extension --torique. Ils s'inscrivent eux-mêmes auprès de
// TestsUnitaires et sont lancés par "make test" avec les autres.

#include "extensions/torique/ExtensionTorique.h"
#include "extensions/torique/GrilleTorique.h"
#include "io/GestionnaireFichier.h"
#include "metier/Jeu.h"
#include "metier/RegleConway.h"
#include "tests/TestsUnitaires.h"

#include <cstdio>
#include <fstream>
#include <string>

namespace {

std::unique_ptr<Grille> torique(const std::vector<std::string>& lignes) {
    return TestsUnitaires::grilleDepuis(lignes, FabriqueCellule(), [](int l, int c) {
        return std::make_unique<GrilleTorique>(l, c);
    });
}

std::unique_ptr<Grille> bornee(const std::vector<std::string>& lignes) {
    return TestsUnitaires::grilleDepuis(lignes);
}

void testsTorique() {
    using T = TestsUnitaires;

    // Coin haut-gauche : sur un tore 3x3, toutes les autres cases sont voisines.
    auto pleine = torique({"111", "111", "111"});
    T::verifier(pleine->compterVoisinesVivantes(0, 0) == 8, "sur un tore, un coin a 8 voisines");

    auto coins = torique({"10001", "00000", "00000", "00000", "10001"});
    T::verifier(coins->compterVoisinesVivantes(0, 0) == 3 && bornee({"10001", "00000", "00000", "00000", "10001"})
                                                                     ->compterVoisinesVivantes(0, 0) == 0,
                "les 4 coins sont voisins sur un tore, pas sur une grille bornee");

    // Un blinker posé sur le bord gauche « traverse » le bord.
    T::verifier(T::testerGrille(torique({"00000", "10000", "10000", "10000", "00000"}),
                                *torique({"00000", "00000", "11001", "00000", "00000"}), 1),
                "un blinker sur le bord deborde de l'autre cote");

    // Le glider se décale d'une case en diagonale toutes les 4 itérations :
    // sur un tore 5x5, il revient à sa place après 5 x 4 = 20 itérations.
    T::verifier(T::testerGrille(torique({"01000", "00100", "11100", "00000", "00000"}),
                                *torique({"01000", "00100", "11100", "00000", "00000"}), 20),
                "le glider fait le tour du tore et revient a sa place en 20 iterations");

    // Sur une grille bornée, le même glider finit en bloc dans le coin.
    Jeu jeuBorne(bornee({"01000", "00100", "11100", "00000", "00000"}), std::make_unique<RegleConway>());
    jeuBorne.executer(20);
    T::verifier(jeuBorne.getGrille() != *bornee({"01000", "00100", "11100", "00000", "00000"}),
                "sans tore, le glider ne revient pas (difference avec la grille bornee)");

    // Le contexte configuré par l'extension fait lire une GrilleTorique.
    ContexteExtensions contexte;
    ExtensionTorique().configurer(contexte);
    const std::string chemin = "test_torique.txt";
    {
        std::ofstream fichier(chemin);
        fichier << "2 2\n0 1\n1 0\n";
    }
    std::unique_ptr<Grille> lue = GestionnaireFichier(contexte.fabrique, contexte.createurGrille).chargerGrille(chemin);
    std::remove(chemin.c_str());
    T::verifier(dynamic_cast<GrilleTorique*>(lue.get()) != nullptr,
                "avec --torique, le fichier est charge dans une GrilleTorique");
}

const bool inscrit = TestsUnitaires::enregistrerTestsExtension("Grille torique", &testsTorique);

}  // namespace
