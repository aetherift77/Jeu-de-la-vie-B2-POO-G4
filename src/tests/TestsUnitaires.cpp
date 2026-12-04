#include "tests/TestsUnitaires.h"

#include "controle/Simulation.h"
#include "extensions/RegistreExtensions.h"
#include "ihm/IVue.h"
#include "io/GestionnaireFichier.h"
#include "metier/Cellule.h"
#include "metier/EtatMort.h"
#include "metier/EtatVivant.h"
#include "metier/FabriqueCellule.h"
#include "metier/Jeu.h"
#include "metier/RegleConway.h"

#include <filesystem>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

// Type de cellule fictif, pour vérifier qu'on peut en ajouter un sans
// modifier la fabrique, la grille ni le lecteur de fichier.
class CelluleSpeciale : public Cellule {
public:
    CelluleSpeciale() : Cellule(std::make_unique<EtatMort>()) {}
    bool estObstacle() const override { return true; }
    char versCaractere() const override { return 'X'; }
};

// Vue factice (« doublure de test ») : elle n'affiche rien, elle compte
// seulement les appels. Elle permet de tester Simulation sans console ni fenêtre,
// ce qui n'est possible que parce que Simulation ne dépend que de l'interface IVue.
class VueFactice : public IVue {
public:
    explicit VueFactice(int fermerApres = -1) : fermerApresNbAffichages(fermerApres) {}
    void afficher(const Jeu&) override { ++nbAffichages; }
    void gererEvenements(Simulation&) override {}
    bool estOuverte() const override {
        return fermerApresNbAffichages < 0 || nbAffichages < fermerApresNbAffichages;
    }
    void terminer(const Jeu& jeu) override {
        ++nbTerminer;
        iterationFinale = jeu.getIteration();
    }

    int nbAffichages = 0;
    int nbTerminer = 0;
    int iterationFinale = -1;

private:
    int fermerApresNbAffichages;
};

// Extension minimale, uniquement pour tester le registre.
class ExtensionDeTest : public Extension {
public:
    std::string option() const override { return "--extension-de-test"; }
    std::string description() const override { return "sert uniquement aux tests"; }
    void configurer(ContexteExtensions& contexte) const override { contexte.arretSurStabilite = false; }
};

// Grille qui se reconnaît, pour vérifier que le créateur de grille est bien utilisé.
class GrilleMarquee : public Grille {
public:
    using Grille::Grille;
};

}  // namespace

int TestsUnitaires::nbReussis = 0;
int TestsUnitaires::nbEchecs = 0;

// ---------- Outils ----------

std::unique_ptr<Grille> TestsUnitaires::grilleDepuis(
    const std::vector<std::string>& lignes, const FabriqueCellule& fabrique,
    const std::function<std::unique_ptr<Grille>(int, int)>& creerGrille) {
    int nbL = static_cast<int>(lignes.size());
    int nbC = static_cast<int>(lignes.at(0).size());
    std::unique_ptr<Grille> grille = creerGrille ? creerGrille(nbL, nbC) : std::make_unique<Grille>(nbL, nbC);
    for (int l = 0; l < nbL; ++l) {
        for (int c = 0; c < nbC; ++c) {
            grille->placerCellule(l, c, fabrique.creer(lignes[l].at(c)));
        }
    }
    return grille;
}

namespace {
struct TestsExtension {
    std::string nom;
    void (*fonction)();
};

// Créée au premier appel : les inscriptions peuvent avoir lieu avant main().
std::vector<TestsExtension>& testsDesExtensions() {
    static std::vector<TestsExtension> liste;
    return liste;
}
}  // namespace

bool TestsUnitaires::enregistrerTestsExtension(const std::string& nom, void (*fonction)()) {
    testsDesExtensions().push_back({nom, fonction});
    return true;
}

void TestsUnitaires::afficher(const Grille& grille) {
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        std::cout << "      ";
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            std::cout << grille.getCellule(l, c).versCaractere();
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
    verifier(!regle.calculerEtatSuivant(vivant, 0)->estVivante(), "une vivante avec 0 voisine meurt");
    verifier(!regle.calculerEtatSuivant(vivant, 8)->estVivante(), "une vivante avec 8 voisines meurt");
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

void TestsUnitaires::testsFabrique() {
    std::cout << "Fabrique de cellules\n";
    FabriqueCellule fabrique;
    verifier(fabrique.codesAcceptes() == "0, 1", "par defaut, seuls 0 et 1 sont acceptes");
    verifier(fabrique.creer('1')->estVivante() && !fabrique.creer('0')->estVivante(),
             "'1' cree une vivante et '0' une morte");
    verifier(fabrique.creer('1')->versCaractere() == '1' && fabrique.creer('0')->versCaractere() == '0',
             "une cellule reecrit le meme code que celui qui l'a creee");

    bool refuse = false;
    try {
        fabrique.creer('7');
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "un code inconnu est refuse");

    fabrique.enregistrer('X', [] { return std::make_unique<CelluleSpeciale>(); });
    std::unique_ptr<Cellule> speciale = fabrique.creer('X');
    verifier(fabrique.connait('X') && speciale->estObstacle() && speciale->versCaractere() == 'X',
             "un nouveau type de cellule s'ajoute sans modifier la fabrique");

    refuse = false;
    try {
        fabrique.enregistrer('1', [] { return std::make_unique<CelluleSpeciale>(); });
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "un code deja utilise ne peut pas etre redefini");
}

void TestsUnitaires::testsSimulation() {
    std::cout << "Simulation (avec une vue factice)\n";

    // Le blinker ne se stabilise jamais : on va jusqu'au maximum.
    auto vue = std::make_unique<VueFactice>();
    VueFactice* espion = vue.get();  // la Simulation possède la vue ; on garde juste un regard dessus
    Simulation blinker(Jeu(grilleDepuis({"00000", "00000", "01110", "00000", "00000"}),
                           std::make_unique<RegleConway>()),
                       std::move(vue), 5);
    blinker.lancer();
    verifier(espion->nbAffichages == 6 && espion->iterationFinale == 5 && espion->nbTerminer == 1,
             "s'arrete au maximum : 1 affichage initial + 5 iterations, puis terminer()");

    // Le bloc est stable dès la première itération.
    vue = std::make_unique<VueFactice>();
    espion = vue.get();
    Simulation bloc(Jeu(grilleDepuis({"0000", "0110", "0110", "0000"}), std::make_unique<RegleConway>()),
                    std::move(vue), 100);
    bloc.lancer();
    verifier(espion->iterationFinale == 1 && bloc.estTerminee(), "s'arrete des que la grille est stable");

    // L'utilisateur ferme la vue après 3 affichages.
    vue = std::make_unique<VueFactice>(3);
    espion = vue.get();
    Simulation fermee(Jeu(grilleDepuis({"00000", "00000", "01110", "00000", "00000"}),
                          std::make_unique<RegleConway>()),
                      std::move(vue), 100);
    fermee.lancer();
    verifier(espion->iterationFinale == 2 && espion->nbTerminer == 1, "s'arrete quand la vue est fermee");

    // Pause, pas à pas et délai.
    Simulation reglages(Jeu(grilleDepuis({"0000", "0110", "0110", "0000"}), std::make_unique<RegleConway>()),
                        std::make_unique<VueFactice>(), 10);
    reglages.basculerPause();
    bool pauseOk = reglages.estEnPause();
    reglages.basculerPause();
    verifier(pauseOk && !reglages.estEnPause(), "la pause s'active et se desactive");

    bool refuse = false;
    try {
        reglages.setDelai(-1);
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "un delai negatif est refuse");

    refuse = false;
    try {
        Simulation sansVue(Jeu(grilleDepuis({"0"}), std::make_unique<RegleConway>()), nullptr, 10);
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "une simulation sans vue est refusee");
}

// Écrit un petit fichier temporaire et renvoie son chemin.
static std::string fichierTemporaire(const std::string& nom, const std::string& contenu) {
    std::filesystem::path chemin = std::filesystem::temp_directory_path() / nom;
    std::ofstream(chemin) << contenu;
    return chemin.string();
}

// Vrai si la lecture du fichier lève bien une ErreurFichier (et pas autre chose).
static bool lectureRefusee(const std::string& nom, const std::string& contenu) {
    std::string chemin = fichierTemporaire(nom, contenu);
    bool refuse = false;
    try {
        GestionnaireFichier().chargerGrille(chemin);
    } catch (const ErreurFichier&) {
        refuse = true;
    }
    std::filesystem::remove(chemin);
    return refuse;
}

void TestsUnitaires::testsFichiers() {
    std::cout << "Lecture et ecriture de fichiers\n";
    GestionnaireFichier gestionnaire;

    std::string chemin = fichierTemporaire("jdlv_blinker.txt", "3 3\n0 0 0\n1 1 1\n0 0 0\n");
    auto lue = gestionnaire.chargerGrille(chemin);
    verifier(*lue == *grilleDepuis({"000", "111", "000"}), "un fichier correct est bien lu");

    gestionnaire.sauvegarderGrille(*lue, chemin);
    verifier(*gestionnaire.chargerGrille(chemin) == *lue,
             "une grille ecrite puis relue est identique (meme format)");
    std::filesystem::remove(chemin);

    chemin = fichierTemporaire("jdlv_windows.txt", "2 2\r\n0 1\r\n\r\n1 0\r\n");
    verifier(*gestionnaire.chargerGrille(chemin) == *grilleDepuis({"01", "10"}),
             "fins de ligne Windows et lignes vides acceptees");
    std::filesystem::remove(chemin);

    bool refuse = false;
    try {
        gestionnaire.chargerGrille("fichier_qui_n_existe_pas.txt");
    } catch (const ErreurFichier&) {
        refuse = true;
    }
    verifier(refuse, "un fichier absent est refuse");

    verifier(lectureRefusee("jdlv_e1.txt", "trois 3\n0 0 0\n"), "une premiere ligne invalide est refusee");
    verifier(lectureRefusee("jdlv_e2.txt", "0 3\n"), "des dimensions nulles sont refusees");
    verifier(lectureRefusee("jdlv_e3.txt", "2 3\n0 1 0\n0 1\n"), "une ligne trop courte est refusee");
    verifier(lectureRefusee("jdlv_e4.txt", "2 2\n0 2\n0 1\n"), "une valeur autre que 0 ou 1 est refusee");
    verifier(lectureRefusee("jdlv_e5.txt", "3 2\n0 1\n1 0\n"), "une matrice incomplete est refusee");
    verifier(lectureRefusee("jdlv_e6.txt", "1 2\n0 1\n1 1\n"), "une ligne en trop est refusee");
    verifier(lectureRefusee("jdlv_e7.txt", ""), "un fichier vide est refuse");

    std::string dossier = GestionnaireFichier::creerDossierSortie("exemples/jdlv_test.txt");
    verifier(dossier == "jdlv_test_out" && std::filesystem::is_directory(dossier),
             "le dossier de sortie s'appelle <nom_du_fichier>_out");
    std::filesystem::remove_all(dossier);
}

void TestsUnitaires::testsSocleExtensions() {
    std::cout << "Socle des extensions\n";

    RegistreExtensions::enregistrer(std::make_unique<ExtensionDeTest>());
    const Extension* trouvee = RegistreExtensions::trouver("--extension-de-test");
    verifier(trouvee != nullptr && RegistreExtensions::trouver("--inconnue") == nullptr,
             "le registre retrouve une extension par son option");

    bool refuse = false;
    try {
        RegistreExtensions::enregistrer(std::make_unique<ExtensionDeTest>());
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "deux extensions ne peuvent pas avoir la meme option");

    ContexteExtensions contexte;
    trouvee->configurer(contexte);
    verifier(!contexte.arretSurStabilite, "une extension modifie le contexte qu'on lui donne");

    // Le gestionnaire de fichiers crée la grille avec le créateur fourni.
    const std::string chemin = "test_socle_extensions.txt";
    {
        std::ofstream fichier(chemin);
        fichier << "2 2\n0 1\n1 0\n";
    }
    GestionnaireFichier gestionnaire(FabriqueCellule(),
                                     [](int l, int c) { return std::make_unique<GrilleMarquee>(l, c); });
    std::unique_ptr<Grille> lue = gestionnaire.chargerGrille(chemin);
    std::remove(chemin.c_str());
    verifier(dynamic_cast<GrilleMarquee*>(lue.get()) != nullptr,
             "le gestionnaire de fichiers utilise le createur de grille fourni");

    // Une cellule posée entre deux itérations relance une grille stable.
    Jeu jeu(grilleDepuis({"0000", "0110", "0110", "0000"}), std::make_unique<RegleConway>());
    jeu.iterer();
    bool stableAvant = jeu.estStable();
    jeu.placerCellule(0, 0, std::make_unique<Cellule>(std::make_unique<EtatVivant>()));
    verifier(stableAvant && !jeu.estStable() && jeu.getGrille().getCellule(0, 0).estVivante(),
             "placer une cellule rend la grille de nouveau instable");

    // Sans arrêt sur stabilité, la simulation va jusqu'au maximum.
    auto vue = std::make_unique<VueFactice>();
    VueFactice* espion = vue.get();
    Simulation sansArret(Jeu(grilleDepuis({"0000", "0110", "0110", "0000"}), std::make_unique<RegleConway>()),
                         std::move(vue), 7);
    sansArret.setArretSurStabilite(false);
    sansArret.lancer();
    verifier(espion->iterationFinale == 7, "sans arret sur stabilite, la simulation va jusqu'au maximum");
}

void TestsUnitaires::lancerTous() {
    nbReussis = 0;
    nbEchecs = 0;
    testsRegle();
    testsGrille();
    testsMotifs();
    testsJeu();
    testsFabrique();
    testsSimulation();
    testsFichiers();
    testsSocleExtensions();
    for (const TestsExtension& tests : testsDesExtensions()) {
        std::cout << "[extension] " << tests.nom << "\n";
        tests.fonction();
    }
    std::cout << "\n" << nbReussis << " test(s) reussi(s), " << nbEchecs << " echec(s)\n";
}

int TestsUnitaires::getNbEchecs() {
    return nbEchecs;
}
