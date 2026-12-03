#ifndef TESTS_UNITAIRES_H
#define TESTS_UNITAIRES_H

#include "metier/Grille.h"

#include <memory>
#include <string>
#include <vector>

class TestsUnitaires {
public:
    // Fonction demandée par l'énoncé : fait évoluer la grille initiale
    // nbIterations fois puis la compare à la grille attendue.
    static bool testerGrille(std::unique_ptr<Grille> initiale, const Grille& attendue,
                             int nbIterations);
    static void lancerTous();
    static int getNbEchecs();

private:
    // Construit une grille à partir de lignes de '0' et '1', ex. {"010", "111"}.
    static std::unique_ptr<Grille> grilleDepuis(const std::vector<std::string>& lignes);
    static void afficher(const Grille& grille);
    static void verifier(bool condition, const std::string& nom);

    static void testsRegle();
    static void testsGrille();
    static void testsMotifs();
    static void testsJeu();
    static void testsFabrique();
    static void testsSimulation();
    static void testsFichiers();

    static int nbReussis;
    static int nbEchecs;
};

#endif
