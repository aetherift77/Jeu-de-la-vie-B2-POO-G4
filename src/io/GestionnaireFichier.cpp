#include "io/GestionnaireFichier.h"


#include <filesystem>
#include <fstream>
#include <sstream>
#include <utility>
#include <vector>

ErreurFichier::ErreurFichier(const std::string& message) : std::runtime_error(message) {}

namespace {

// Au-delà, la grille prendrait trop de mémoire (une cellule = un objet alloué).
const int DIMENSION_MAX = 1000;

// Enlève le '\r' final des fichiers enregistrés sous Windows (fin de ligne CRLF).
void retirerRetourChariot(std::string& ligne) {
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }
}

// Vrai si la ligne ne contient que des espaces (ou rien).
bool estVide(const std::string& ligne) {
    return ligne.find_first_not_of(" \t") == std::string::npos;
}

// Préfixe commun des messages : "glider.txt, ligne 4 : "
std::string position(const std::string& chemin, int numLigne) {
    return chemin + ", ligne " + std::to_string(numLigne) + " : ";
}

// Lit la première ligne "nbLignes nbColonnes".
void lireDimensions(const std::string& ligne, const std::string& chemin,
                    int& nbLignes, int& nbColonnes) {
    std::istringstream flux(ligne);
    std::string reste;
    if (!(flux >> nbLignes >> nbColonnes) || (flux >> reste)) {
        throw ErreurFichier(position(chemin, 1)
                            + "la première ligne doit contenir deux entiers : "
                              "le nombre de lignes puis le nombre de colonnes");
    }
    if (nbLignes <= 0 || nbColonnes <= 0) {
        throw ErreurFichier(position(chemin, 1)
                            + "les dimensions doivent être strictement positives (lu : "
                            + std::to_string(nbLignes) + " " + std::to_string(nbColonnes) + ")");
    }
    if (nbLignes > DIMENSION_MAX || nbColonnes > DIMENSION_MAX) {
        throw ErreurFichier(position(chemin, 1) + "grille trop grande (maximum "
                            + std::to_string(DIMENSION_MAX) + " x " + std::to_string(DIMENSION_MAX) + ")");
    }
}

// Découpe une ligne de la matrice et vérifie chaque code auprès de la fabrique.
std::vector<char> lireLigneMatrice(const std::string& ligne, const std::string& chemin,
                                   int numLigne, int nbColonnes, const FabriqueCellule& fabrique) {
    std::istringstream flux(ligne);
    std::string valeur;
    std::vector<char> cellules;
    while (flux >> valeur) {
        if (valeur.size() != 1 || !fabrique.connait(valeur[0])) {
            throw ErreurFichier(position(chemin, numLigne) + "valeur invalide \"" + valeur
                                + "\" (colonne " + std::to_string(cellules.size() + 1)
                                + ") : valeurs acceptées : " + fabrique.codesAcceptes());
        }
        cellules.push_back(valeur[0]);
    }
    if (static_cast<int>(cellules.size()) != nbColonnes) {
        throw ErreurFichier(position(chemin, numLigne) + std::to_string(cellules.size())
                            + " valeur(s) au lieu de " + std::to_string(nbColonnes)
                            + " annoncée(s) en première ligne");
    }
    return cellules;
}

}  // namespace

GestionnaireFichier::GestionnaireFichier(FabriqueCellule f, CreateurGrille creer)
    : fabrique(std::move(f)), createurGrille(std::move(creer)) {
    if (!createurGrille) {
        createurGrille = [](int nbL, int nbC) { return std::make_unique<Grille>(nbL, nbC); };
    }
}

std::unique_ptr<Grille> GestionnaireFichier::chargerGrille(const std::string& chemin) const {
    if (std::filesystem::is_directory(chemin)) {
        throw ErreurFichier("\"" + chemin + "\" est un dossier, pas un fichier de grille");
    }
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("impossible d'ouvrir le fichier \"" + chemin
                            + "\" : vérifiez le chemin et le nom du fichier");
    }

    std::string ligne;
    int numLigne = 0;

    // 1. Première ligne non vide : les dimensions.
    int nbLignes = 0;
    int nbColonnes = 0;
    bool dimensionsLues = false;
    while (std::getline(fichier, ligne)) {
        ++numLigne;
        retirerRetourChariot(ligne);
        if (!estVide(ligne)) {
            lireDimensions(ligne, chemin, nbLignes, nbColonnes);
            dimensionsLues = true;
            break;
        }
    }
    if (!dimensionsLues) {
        throw ErreurFichier("le fichier \"" + chemin + "\" est vide");
    }

    // 2. La matrice : nbLignes lignes non vides de nbColonnes valeurs.
    std::unique_ptr<Grille> grille = createurGrille(nbLignes, nbColonnes);
    int lignesLues = 0;
    while (lignesLues < nbLignes && std::getline(fichier, ligne)) {
        ++numLigne;
        retirerRetourChariot(ligne);
        if (estVide(ligne)) {
            continue;  // on tolère les lignes vides
        }
        std::vector<char> codes = lireLigneMatrice(ligne, chemin, numLigne, nbColonnes, fabrique);
        for (int c = 0; c < nbColonnes; ++c) {
            grille->placerCellule(lignesLues, c, fabrique.creer(codes[c]));
        }
        ++lignesLues;
    }
    if (lignesLues < nbLignes) {
        throw ErreurFichier("matrice incomplète dans \"" + chemin + "\" : "
                            + std::to_string(lignesLues) + " ligne(s) trouvée(s) au lieu de "
                            + std::to_string(nbLignes) + " annoncée(s) en première ligne");
    }

    // 3. Rien d'autre ne doit suivre la matrice.
    while (std::getline(fichier, ligne)) {
        ++numLigne;
        retirerRetourChariot(ligne);
        if (!estVide(ligne)) {
            throw ErreurFichier(position(chemin, numLigne) + "ligne en trop : la matrice devait faire "
                                + std::to_string(nbLignes) + " ligne(s)");
        }
    }

    return grille;
}

void GestionnaireFichier::sauvegarderGrille(const Grille& grille, const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("impossible d'écrire le fichier \"" + chemin + "\"");
    }
    fichier << grille.getNbLignes() << " " << grille.getNbColonnes() << "\n";
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            if (c > 0) {
                fichier << " ";
            }
            fichier << grille.getCellule(l, c).versCaractere();
        }
        fichier << "\n";
    }
}

std::string GestionnaireFichier::creerDossierSortie(const std::string& cheminEntree) {
    // "exemples/glider.txt" -> "glider" (nom du fichier sans dossier ni extension)
    std::string nom = std::filesystem::path(cheminEntree).stem().string();
    std::string dossier = nom + "_out";
    std::error_code erreur;
    std::filesystem::create_directories(dossier, erreur);
    if (erreur) {
        throw ErreurFichier("impossible de créer le dossier \"" + dossier + "\" : " + erreur.message());
    }
    // On supprime les sorties d'un lancement précédent pour ne pas les mélanger avec les nouvelles.
    for (const auto& entree : std::filesystem::directory_iterator(dossier)) {
        std::string nomFichier = entree.path().filename().string();
        if (entree.is_regular_file() && nomFichier.rfind("iteration_", 0) == 0) {
            std::filesystem::remove(entree.path(), erreur);
        }
    }
    return dossier;
}
