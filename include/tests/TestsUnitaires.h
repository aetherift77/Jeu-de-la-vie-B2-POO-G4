#ifndef TESTS_UNITAIRES_H
#define TESTS_UNITAIRES_H

#include "metier/FabriqueCellule.h"
#include "metier/Grille.h"

#include <functional>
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

    // --- Outils publics, utilisés aussi par les tests des extensions ---

    // Construit une grille à partir de lignes de codes, ex. {"010", "111"}.
    // Par défaut : codes '0'/'1' et Grille classique ; une extension peut fournir
    // sa propre fabrique (nouveaux codes) et son propre créateur de grille.
    static std::unique_ptr<Grille> grilleDepuis(
        const std::vector<std::string>& lignes, const FabriqueCellule& fabrique = FabriqueCellule(),
        const std::function<std::unique_ptr<Grille>(int, int)>& creerGrille = nullptr);
    static void verifier(bool condition, const std::string& nom);

    // Inscription des tests d'une extension : ils seront lancés par lancerTous(),
    // après les tests du programme de base. À appeler depuis le fichier de tests
    // de l'extension, via une variable statique (voir src/tests/extensions/).
    static bool enregistrerTestsExtension(const std::string& nom, void (*fonction)());

private:
    static void afficher(const Grille& grille);

    static void testsRegle();
    static void testsGrille();
    static void testsMotifs();
    static void testsJeu();
    static void testsFabrique();
    static void testsSimulation();
    static void testsFichiers();
    static void testsSocleExtensions();

    static int nbReussis;
    static int nbEchecs;
};

#endif
