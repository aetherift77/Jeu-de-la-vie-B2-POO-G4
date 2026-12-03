#ifndef FABRIQUE_CELLULE_H
#define FABRIQUE_CELLULE_H

#include "metier/Cellule.h"

#include <functional>
#include <map>
#include <memory>
#include <string>

// Associe un code de fichier (un caractère) à une façon de créer la cellule.
// Par défaut : '0' -> cellule morte, '1' -> cellule vivante.
//
// Pour ajouter un type de cellule (ex. obstacle), on l'enregistre ici :
//   fabrique.enregistrer('2', [] { return std::make_unique<CelluleObstacle>(...); });
// Ni le lecteur de fichier ni la grille n'ont besoin d'être modifiés.
// La cellule créée doit renvoyer le même code dans versCaractere(),
// pour que l'écriture puis la relecture d'un fichier donnent la même grille.
class FabriqueCellule {
public:
    using Createur = std::function<std::unique_ptr<Cellule>()>;

    FabriqueCellule();

    // Lève std::invalid_argument si le code est un espace, est déjà pris,
    // ou si le créateur est vide.
    void enregistrer(char code, Createur createur);

    bool connait(char code) const;
    // Lève std::invalid_argument si le code est inconnu.
    std::unique_ptr<Cellule> creer(char code) const;
    // Liste des codes acceptés, pour les messages d'erreur : "0, 1".
    std::string codesAcceptes() const;

private:
    std::map<char, Createur> createurs;
};

#endif
