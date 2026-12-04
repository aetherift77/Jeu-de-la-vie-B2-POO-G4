// Tests de l'extension --motifs. Ils s'inscrivent eux-mêmes auprès de
// TestsUnitaires et sont lancés par "make test" avec les autres.

#include "controle/Simulation.h"
#include "extensions/motifs/BibliothequeMotifs.h"
#include "extensions/motifs/ExtensionMotifs.h"
#include "extensions/motifs/Motif.h"
#include "ihm/IVue.h"
#include "metier/Grille.h"
#include "metier/Jeu.h"
#include "metier/RegleConway.h"
#include "tests/TestsUnitaires.h"

#include <set>
#include <stdexcept>
#include <string>

namespace {

// Vue qui n'affiche rien : les motifs se posent sur une Simulation, sans fenêtre.
class VueMuette : public IVue {
public:
    void afficher(const Jeu&) override {}
    void gererEvenements(Simulation&) override {}
    bool estOuverte() const override { return true; }
    void terminer(const Jeu&) override {}
};

Simulation simulationVide(int nbLignes, int nbColonnes) {
    std::vector<std::string> lignes(nbLignes, std::string(nbColonnes, '0'));
    return Simulation(Jeu(TestsUnitaires::grilleDepuis(lignes), std::make_unique<RegleConway>()),
                      std::make_unique<VueMuette>(), 100);
}

const Motif& motif(char touche) {
    for (const Motif& m : BibliothequeMotifs::tous()) {
        if (m.getTouche() == touche) {
            return m;
        }
    }
    throw std::logic_error("motif introuvable");
}

void testsMotifs() {
    using T = TestsUnitaires;

    Motif glider("glider", 'G', {".#.", "..#", "###"});
    T::verifier(glider.getCellules().size() == 5 && glider.getHauteur() == 3 && glider.getLargeur() == 3,
                "un motif lit son dessin (5 cellules, 3 x 3)");

    bool refuse = false;
    try {
        Motif vide("vide", 'X', {"...", "..."});
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    T::verifier(refuse, "un motif sans cellule vivante est refuse");

    // Posé au centre d'une grille vide, le glider apparaît centré sur la case visée.
    Simulation simulation = simulationVide(6, 6);
    glider.placer(simulation, 2, 2);
    T::verifier(simulation.getGrille()
                    == *T::grilleDepuis({"000000", "001000", "000100", "011100", "000000", "000000"}),
                "un motif se pose centre sur la case visee");

    // Posé dans un coin, ce qui dépasse est ignoré, sans erreur.
    Simulation coin = simulationVide(4, 4);
    glider.placer(coin, 0, 0);
    T::verifier(coin.getGrille() == *T::grilleDepuis({"0100", "1100", "0000", "0000"}),
                "les cases qui sortent de la grille sont ignorees");

    // Les motifs de la bibliothèque ont des touches distinctes, et jamais N (pas à pas).
    std::set<char> touches;
    bool touchesValides = true;
    for (const Motif& m : BibliothequeMotifs::tous()) {
        touchesValides = touchesValides && m.getTouche() >= 'A' && m.getTouche() <= 'Z' && m.getTouche() != 'N';
        touches.insert(m.getTouche());
    }
    T::verifier(touchesValides && touches.size() == BibliothequeMotifs::tous().size(),
                "chaque motif a sa propre touche (A-Z, sauf N)");

    // Le canon de Gosper (36 cellules) tire un nouveau glider toutes les 30 itérations :
    // il ne se stabilise jamais et sa population augmente.
    auto population = [](const Grille& g) {
        int n = 0;
        for (int l = 0; l < g.getNbLignes(); ++l) {
            for (int c = 0; c < g.getNbColonnes(); ++c) {
                n += g.getCellule(l, c).estVivante() ? 1 : 0;
            }
        }
        return n;
    };
    Simulation canon = simulationVide(40, 60);
    motif('C').placer(canon, 10, 25);
    int populationDepart = population(canon.getGrille());
    canon.lancer();  // 100 itérations au maximum, délai 0
    T::verifier(populationDepart == 36 && population(canon.getGrille()) > populationDepart,
                "le canon de Gosper pose 36 cellules et sa population augmente");

    // En mode graphique, l'extension ajoute une touche par motif et ne s'arrête plus sur une grille stable.
    ContexteExtensions graphique;
    graphique.mode = "graphique";
    ExtensionMotifs().configurer(graphique);
    T::verifier(graphique.actionsClavier.size() == BibliothequeMotifs::tous().size() && !graphique.arretSurStabilite,
                "en mode graphique : une touche par motif, pas d'arret sur grille stable");

    ContexteExtensions console;
    console.mode = "console";
    ExtensionMotifs().configurer(console);
    T::verifier(console.actionsClavier.empty() && console.arretSurStabilite,
                "en mode console, l'extension n'a aucun effet");
}

const bool inscrit = TestsUnitaires::enregistrerTestsExtension("Motifs", &testsMotifs);

}  // namespace
