#ifndef GESTIONNAIRE_FICHIER_H
#define GESTIONNAIRE_FICHIER_H

#include "metier/FabriqueCellule.h"
#include "metier/Grille.h"

#include <functional>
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
    // Fonction qui crée une grille vide de la bonne classe (Grille par défaut).
    // Une extension peut la remplacer, par exemple pour créer une grille torique.
    using CreateurGrille = std::function<std::unique_ptr<Grille>(int nbLignes, int nbColonnes)>;

    // La fabrique dit quels codes de cellule sont acceptés dans les fichiers.
    // Par défaut : '0' (morte) et '1' (vivante), et une Grille classique.
    explicit GestionnaireFichier(FabriqueCellule fabrique = FabriqueCellule(),
                                 CreateurGrille createurGrille = nullptr);

    // Lit un fichier au format :
    //   ligne 1     : nbLignes nbColonnes
    //   lignes 2..  : nbLignes lignes de nbColonnes codes séparés par des espaces
    // Chaque code doit être connu de la fabrique (0 et 1 par défaut).
    // Lève ErreurFichier si le fichier est absent ou mal formé.
    std::unique_ptr<Grille> chargerGrille(const std::string& chemin) const;

    // Écrit la grille au même format que l'entrée (code de chaque cellule).
    void sauvegarderGrille(const Grille& grille, const std::string& chemin) const;

    // Crée (si besoin) le dossier <nom_du_fichier>_out dans le dossier courant,
    // en retire les anciens fichiers iteration_*.txt, et renvoie son chemin.
    // Ex. : "exemples/glider.txt" -> "glider_out".
    static std::string creerDossierSortie(const std::string& cheminEntree);

private:
    FabriqueCellule fabrique;
    CreateurGrille createurGrille;
};

#endif
