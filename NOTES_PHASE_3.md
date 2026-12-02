# Phase 3 – Mode console

## Ce qui a été ajouté

- `src/io/GestionnaireFichier.h/.cpp`
  - `chargerGrille(chemin)` : lit la première ligne (lignes, colonnes) puis la matrice de 0 et 1.
  - `sauvegarderGrille(grille, chemin)` : écrit la grille au même format que l'entrée.
  - `creerDossierSortie(cheminEntree)` : crée `<nom_du_fichier>_out/` dans le dossier courant et y supprime les anciens `iteration_*.txt`.
  - `ErreurFichier` : exception levée pour toute erreur de fichier, avec un message qui donne le fichier, la ligne et la cause.
- `src/main.cpp` : `./jeu_de_la_vie <fichier> [mode] [nbIterations]`
  - mode `console` par défaut, `graphique` refusé proprement pour l'instant ;
  - 100 itérations par défaut, arrêt anticipé si la grille devient stable ;
  - sorties dans `<nom>_out/iteration_1.txt`, `iteration_2.txt`, etc.
- `Makefile` : nouvelle cible `jeu_de_la_vie` (`make` compile le jeu et les tests).
- Tests de la partie fichiers : 12 tests `testsFichiers()` prêts (fichier correct, aller-retour écriture/lecture, fins de ligne Windows, chaque cas d'erreur, nom du dossier de sortie). Pas encore ajoutés à `tests/TestsUnitaires` : à intégrer après accord.

## Erreurs gérées (message clair, code de retour 1, pas de plantage)

| Cas | Exemple de message |
|---|---|
| fichier absent | impossible d'ouvrir le fichier "x.txt" : vérifiez le chemin et le nom du fichier |
| dossier au lieu d'un fichier | "exemples" est un dossier, pas un fichier de grille |
| fichier vide | le fichier "x.txt" est vide |
| première ligne invalide | x.txt, ligne 1 : la première ligne doit contenir deux entiers… |
| dimensions nulles ou négatives | x.txt, ligne 1 : les dimensions doivent être strictement positives |
| grille trop grande (> 1000) | x.txt, ligne 1 : grille trop grande (maximum 1000 x 1000) |
| mauvais nombre de valeurs | x.txt, ligne 3 : 2 valeur(s) au lieu de 3 annoncée(s) en première ligne |
| caractère invalide | x.txt, ligne 3 : valeur invalide "2" (colonne 2) : seules les valeurs 0 et 1 sont acceptées |
| matrice incomplète | matrice incomplète dans "x.txt" : 2 ligne(s) trouvée(s) au lieu de 3 |
| ligne en trop | x.txt, ligne 4 : ligne en trop : la matrice devait faire 2 ligne(s) |
| mauvais arguments | usage affiché, ou message sur le mode / le nombre d'itérations |

Les fins de ligne Windows (`\r\n`) et les lignes vides sont acceptées.

## Grille factice

Pas nécessaire : le noyau (`Grille`, `Jeu`, `RegleConway`) était déjà terminé et testé au moment de la phase 3. Le mode console utilise directement la vraie interface.

## Jalon

`./jeu_de_la_vie exemples/glider.txt console 4` produit `glider_out/iteration_1.txt` à `iteration_4.txt`.
Vérifié à la main : à l'itération 4, le glider a retrouvé sa forme de départ, décalé d'une case vers le bas et vers la droite.
