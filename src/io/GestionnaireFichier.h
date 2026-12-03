#ifndef GESTIONNAIRE_FICHIER_H
#define GESTIONNAIRE_FICHIER_H

#include "../metier/Grille.h"

#include <memory>
#include <stdexcept>
#include <string>

// Erreur de lecture ou d'écriture d'un fichier de grille.
// Le message est destiné à l'utilisateur : il dit quoi, où (fichier, ligne) et pourquoi.
class ErreurFichier : public std::runtime_error {
public:
    explicit ErreurFichier(const std::string& message);
};

class GestionnaireFichier {
public:
    // Lit un fichier au format :
    //   ligne 1     : nbLignes nbColonnes
    //   lignes 2..  : nbLignes lignes de nbColonnes valeurs 0 ou 1 séparées par des espaces
    // Lève ErreurFichier si le fichier est absent ou mal formé.
    static std::unique_ptr<Grille> chargerGrille(const std::string& chemin);

    // Écrit la grille au même format que l'entrée.
    static void sauvegarderGrille(const Grille& grille, const std::string& chemin);

    // Crée (si besoin) le dossier <nom_du_fichier>_out dans le dossier courant,
    // en retire les anciens fichiers iteration_*.txt, et renvoie son chemin.
    // Ex. : "exemples/glider.txt" -> "glider_out".
    static std::string creerDossierSortie(const std::string& cheminEntree);
};

#endif
