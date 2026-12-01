#include "TestsUnitaires.h"

#include "../src/metier/Cellule.h"
#include "../src/metier/EtatMort.h"
#include "../src/metier/EtatVivant.h"
#include "../src/metier/Jeu.h"
#include "../src/metier/RegleConway.h"

#include <iostream>
#include <stdexcept>
#include <utility>

int TestsUnitaires::nbReussis = 0;
int TestsUnitaires::nbEchecs = 0;

// ---------- Outils ----------

std::unique_ptr<Grille> TestsUnitaires::grilleDepuis(const std::vector<std::string>& lignes) {
    int nbL = static_cast<int>(lignes.size());
    int nbC = static_cast<int>(lignes.at(0).size());
    auto grille = std::make_unique<Grille>(nbL, nbC);
    for (int l = 0; l < nbL; ++l) {
        for (int c = 0; c < nbC; ++c) {
            if (lignes[l].at(c) == '1') {
                grille->placerCellule(l, c, std::make_unique<Cellule>(std::make_unique<EtatVivant>()));
            }
        }
    }
    return grille;
}

void TestsUnitaires::afficher(const Grille& grille) {
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        std::cout << "      ";
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            std::cout << (grille.getCellule(l, c).estVivante() ? '1' : '0');
        }
        std::cout << "\n";
    }
}

void TestsUnitaires::verifier(bool condition, const std::string& nom) {
    if (condition) {
        ++nbReussis;
        std::cout << "  [OK]    " << nom << "\n";
    } else {
        ++nbEchecs;
        std::cout << "  [ECHEC] " << nom << "\n";
    }
}

bool TestsUnitaires::testerGrille(std::unique_ptr<Grille> initiale, const Grille& attendue,
                                  int nbIterations) {
    Jeu jeu(std::move(initiale), std::make_unique<RegleConway>());
    for (int i = 0; i < nbIterations; ++i) {
        jeu.iterer();
    }
    if (jeu.getGrille() != attendue) {
        std::cout << "    obtenu :\n";
        afficher(jeu.getGrille());
        std::cout << "    attendu :\n";
        afficher(attendue);
        return false;
    }
    return true;
}

// ---------- Tests ----------

void TestsUnitaires::testsRegle() {
    std::cout << "Regle de Conway\n";
    RegleConway regle;
    EtatVivant vivant;
    EtatMort mort;
    verifier(regle.calculerEtatSuivant(mort, 3)->estVivante(), "une morte avec 3 voisines nait");
    verifier(!regle.calculerEtatSuivant(mort, 2)->estVivante(), "une morte avec 2 voisines reste morte");
    verifier(regle.calculerEtatSuivant(vivant, 2)->estVivante(), "une vivante avec 2 voisines survit");
    verifier(regle.calculerEtatSuivant(vivant, 3)->estVivante(), "une vivante avec 3 voisines survit");
    verifier(!regle.calculerEtatSuivant(vivant, 1)->estVivante(), "une vivante avec 1 voisine meurt");
    verifier(!regle.calculerEtatSuivant(vivant, 4)->estVivante(), "une vivante avec 4 voisines meurt");
}

void TestsUnitaires::testsGrille() {
    std::cout << "Grille\n";
    auto g = grilleDepuis({"111",
                           "101",
                           "111"});
    verifier(g->compterVoisinesVivantes(1, 1) == 8, "le centre entoure de vivantes a 8 voisines");
    verifier(g->compterVoisinesVivantes(0, 0) == 2, "un coin ne compte que ses voisines dans la grille");

    bool refuse = false;
    try {
        Grille invalide(0, 5);
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "une dimension nulle est refusee");

    refuse = false;
    try {
        g->placerCellule(3, 0, std::make_unique<Cellule>(std::make_unique<EtatVivant>()));
    } catch (const std::out_of_range&) {
        refuse = true;
    }
    verifier(refuse, "placer une cellule hors de la grille est refuse");

    verifier(*grilleDepuis({"01", "10"}) == *grilleDepuis({"01", "10"}), "deux grilles identiques sont egales");
    verifier(*grilleDepuis({"01", "10"}) != *grilleDepuis({"01", "11"}), "deux grilles differentes ne sont pas egales");
}

void TestsUnitaires::testsMotifs() {
    std::cout << "Motifs classiques (testerGrille)\n";

    verifier(testerGrille(grilleDepuis({"0000", "0110", "0110", "0000"}),
                          *grilleDepuis({"0000", "0110", "0110", "0000"}), 10),
             "le bloc 2x2 ne bouge pas");

    verifier(testerGrille(grilleDepuis({"00000", "00000", "01110", "00000", "00000"}),
                          *grilleDepuis({"00000", "00100", "00100", "00100", "00000"}), 1),
             "le blinker pivote apres 1 iteration");

    verifier(testerGrille(grilleDepuis({"00000", "00000", "01110", "00000", "00000"}),
                          *grilleDepuis({"00000", "00000", "01110", "00000", "00000"}), 2),
             "le blinker revient a sa forme apres 2 iterations");

    verifier(testerGrille(grilleDepuis({"000", "010", "000"}),
                          *grilleDepuis({"000", "000", "000"}), 1),
             "une cellule isolee meurt");

    verifier(testerGrille(grilleDepuis({"010000", "001000", "111000", "000000", "000000", "000000"}),
                          *grilleDepuis({"000000", "001000", "000100", "011100", "000000", "000000"}), 4),
             "le glider s'est deplace d'une case en diagonale apres 4 iterations");

    // Exemple de l'énoncé, itération 1 calculée à la main.
    verifier(testerGrille(grilleDepuis({"0010000000", "0001000000", "0111000000", "0000000000", "0000000000"}),
                          *grilleDepuis({"0000000000", "0101000000", "0011000000", "0010000000", "0000000000"}), 1),
             "exemple de l'enonce, iteration 1");
}

void TestsUnitaires::testsJeu() {
    std::cout << "Jeu (iterations et stabilite)\n";

    Jeu bloc(grilleDepuis({"0000", "0110", "0110", "0000"}), std::make_unique<RegleConway>());
    verifier(!bloc.iterer() && bloc.estStable(), "un bloc est detecte comme stable");

    Jeu blinker(grilleDepuis({"00000", "00000", "01110", "00000", "00000"}), std::make_unique<RegleConway>());
    blinker.executer(10);
    verifier(blinker.getIteration() == 10 && !blinker.estStable(),
             "un oscillateur va jusqu'au nombre maximal d'iterations");

    // Glider sans bords toriques : il finit en bloc dans le coin, puis s'arrête.
    Jeu glider(grilleDepuis({"0100", "0010", "1110", "0000"}), std::make_unique<RegleConway>());
    glider.executer(100);
    verifier(glider.estStable() && glider.getIteration() < 100,
             "executer() s'arrete des que la grille est stable");

    bool refuse = false;
    try {
        Jeu invalide(nullptr, std::make_unique<RegleConway>());
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "un jeu sans grille est refuse");
}

void TestsUnitaires::lancerTous() {
    nbReussis = 0;
    nbEchecs = 0;
    testsRegle();
    testsGrille();
    testsMotifs();
    testsJeu();
    std::cout << "\n" << nbReussis << " test(s) reussi(s), " << nbEchecs << " echec(s)\n";
}

int TestsUnitaires::getNbEchecs() {
    return nbEchecs;
}
