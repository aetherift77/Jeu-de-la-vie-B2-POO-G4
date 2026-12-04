// Tests de l'extension --obstacles. Ils s'inscrivent eux-mêmes auprès de
// TestsUnitaires et sont lancés par "make test" avec les autres.

#include "extensions/obstacles/CelluleObstacle.h"
#include "extensions/obstacles/ExtensionObstacles.h"
#include "io/GestionnaireFichier.h"
#include "tests/TestsUnitaires.h"

#include <cstdio>
#include <fstream>
#include <string>

namespace {

FabriqueCellule fabriqueAvecObstacles() {
    ContexteExtensions contexte;
    ExtensionObstacles().configurer(contexte);
    return contexte.fabrique;
}

std::unique_ptr<Grille> grille(const std::vector<std::string>& lignes) {
    return TestsUnitaires::grilleDepuis(lignes, fabriqueAvecObstacles());
}

void testsObstacles() {
    using T = TestsUnitaires;

    T::verifier(T::testerGrille(grille({"000", "030", "000"}), *grille({"000", "030", "000"}), 5),
                "un obstacle vivant isole ne meurt jamais");

    // Sans obstacle, la case centrale (3 voisines vivantes) naîtrait.
    T::verifier(T::testerGrille(grille({"010", "121", "000"}), *grille({"010", "020", "000"}), 1),
                "un obstacle mort entoure de 3 vivantes ne nait pas");

    // La case centrale a 2 vivantes + 1 obstacle vivant = 3 voisines : elle naît.
    T::verifier(T::testerGrille(grille({"100", "000", "103"}), *grille({"000", "010", "003"}), 1),
                "un obstacle vivant compte comme une voisine vivante");

    T::verifier(T::testerGrille(grille({"200", "000", "002"}), *grille({"200", "000", "002"}), 3),
                "un obstacle mort ne compte pas comme voisine");

    std::unique_ptr<Cellule> mort = fabriqueAvecObstacles().creer('2');
    std::unique_ptr<Cellule> vivant = fabriqueAvecObstacles().creer('3');
    T::verifier(mort->estObstacle() && !mort->estVivante() && mort->versCaractere() == '2'
                    && vivant->estObstacle() && vivant->estVivante() && vivant->versCaractere() == '3',
                "les codes 2 et 3 creent des obstacles et sont reecrits a l'identique");

    // Fichiers : refusés sans l'extension, acceptés et réécrits à l'identique avec.
    const std::string entree = "test_obstacles_entree.txt";
    const std::string sortie = "test_obstacles_sortie.txt";
    const std::string contenu = "2 3\n0 2 1\n3 0 0\n";
    {
        std::ofstream fichier(entree);
        fichier << contenu;
    }
    bool refuse = false;
    try {
        GestionnaireFichier().chargerGrille(entree);
    } catch (const ErreurFichier&) {
        refuse = true;
    }
    T::verifier(refuse, "sans --obstacles, un fichier contenant 2 ou 3 est refuse");

    GestionnaireFichier avecObstacles(fabriqueAvecObstacles());
    avecObstacles.sauvegarderGrille(*avecObstacles.chargerGrille(entree), sortie);
    std::ifstream relu(sortie);
    std::string texte((std::istreambuf_iterator<char>(relu)), std::istreambuf_iterator<char>());
    std::remove(entree.c_str());
    std::remove(sortie.c_str());
    T::verifier(texte == contenu, "avec --obstacles, le fichier est lu puis reecrit a l'identique");
}

const bool inscrit = TestsUnitaires::enregistrerTestsExtension("Cellules obstacles", &testsObstacles);

}  // namespace
