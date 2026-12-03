# Jeu-de-la-vie-B2-POO-G4
Le Projet POO du groupe 4, CESI Nancy
Implémentation en C++ (C++17) du jeu de la vie.

Le jeu se déroule sur une grille de cellules vivantes ou mortes. À chaque génération, toutes les cellules sont mises à jour en même temps selon le nombre de leurs voisines vivantes :

- une cellule morte avec exactement 3 voisines vivantes devient vivante ;
- une cellule vivante avec 2 ou 3 voisines vivantes reste vivante ;
- dans tous les autres cas, la cellule meurt (ou reste morte).

Chaque cellule a 8 voisines (horizontales, verticales et diagonales). Pour l'instant, les cases hors de la grille comptent comme mortes : les bords ne sont pas reliés entre eux.


## Compiler et lancer les tests

Il faut `g++` (ou `clang++`) et `make`.

Le binôme travaille sur deux environnements différents :

- l'un sous **WSL** (Linux intégré à Windows) ;
- l'autre sur une **VM Debian** (VirtualBox).

Le code n'utilise que du C++17 standard et une fonction POSIX (`isatty`), disponibles dans les deux. Il doit compiler sans avertissement et passer tous les tests sur les deux machines avant chaque fusion dans `main`.

```bash
make          # compile le jeu (./jeu_de_la_vie) et les tests (./tests_unitaires)
make test     # compile puis lance les tests
make clean    # supprime build/, les exécutables et les dossiers *_out
```

Si tout va bien, `make test` se termine par :

```
28 test(s) reussi(s), 0 echec(s)
```

`make test` renvoie un code d'erreur dès qu'un test échoue, ce qui permet de s'en servir dans un script.


## Arborescence

```
include/            tous les fichiers d'en-tête (.h), un dossier par module
  metier/             logique du jeu (aucune dépendance à l'affichage ni à SFML)
  io/                 lecture et écriture des fichiers
  ihm/                vues (console ; graphique en phase 4)
  controle/           Simulation, qui pilote le jeu et la vue
  tests/              TestsUnitaires
src/                tous les fichiers source (.cpp), même découpage, plus main.cpp
exemples/           grilles d'exemple
docs/diagrammes/    diagrammes UML
```

Le Makefile passe `-Iinclude` au compilateur : on écrit donc `#include "metier/Grille.h"` depuis n'importe quel fichier.

## Format des fichiers d'entrée

La première ligne donne le nombre de lignes puis le nombre de colonnes. Viennent ensuite les cellules, `1` pour vivante et `0` pour morte, séparées par des espaces :

```
5 5
0 0 0 0 0
0 0 0 0 0
0 1 1 1 0
0 0 0 0 0
0 0 0 0 0
```

Chaque code est **un seul caractère**. Les codes acceptés sont ceux enregistrés dans `FabriqueCellule` : `0` et `1` par défaut. Un nouveau type de cellule (par exemple un obstacle) s'ajoute en enregistrant son code dans la fabrique, sans modifier le lecteur de fichier (voir « Ajouter un type de cellule »).

Les fichiers du dossier `exemples/` servent à tester le programme principal.

## Fonctionnement

### Le calcul d'une génération en deux passes

C'est le point le plus important du projet. Toutes les cellules doivent changer **en même temps** : si on modifiait une cellule tout de suite, ses voisines traitées après elle compteraient déjà son nouvel état, et le résultat serait faux.

`Grille::calculerGenerationSuivante()` fait donc deux parcours de la grille :

1. **Passe 1 :** pour chaque cellule, on compte ses voisines vivantes et on demande à la règle quel sera son état à t+1. Le résultat est rangé dans `etatSuivant`, et l'état actuel n'est pas touché.
2. **Passe 2 :** chaque cellule remplace son état par `etatSuivant`. Au passage, on note si au moins une cellule a changé.

La méthode renvoie `true` si la grille a bougé, `false` sinon.

### La détection d'une grille stable

`Jeu::iterer()` calcule une génération et considère la grille comme stable si rien n'a changé. `Jeu::executer(n)` enchaîne les itérations et s'arrête soit après `n` générations, soit dès que la grille est stable.

Un oscillateur comme le blinker n'est jamais « stable » au sens du code : il change à chaque génération. Il va donc jusqu'au nombre maximal d'itérations, ce qui est le comportement voulu.

## Les classes

- **`EtatCellule`** est une classe abstraite, avec deux implémentations : `EtatVivant` et `EtatMort`. C'est la hiérarchie polymorphe. Chaque état sait dire s'il est vivant, donner son caractère (`'1'` ou `'0'`) et se copier (`cloner()`).
- **`Cellule`** contient son état actuel et son état suivant. `preparerEtatSuivant()` sert à la passe 1 ; `appliquerEtatSuivant()` sert à la passe 2 et renvoie `true` si la cellule a changé.
- **`Regle`** est une classe abstraite qui décide de l'état suivant à partir de l'état actuel et du nombre de voisines. **`RegleConway`** en est l'implémentation (B3/S23). Pour tester une autre règle, il suffit d'écrire une nouvelle classe fille, sans toucher au reste.
- **`Grille`** possède les cellules, compte les voisines et calcule une génération. Elle fournit aussi `operator==` et `operator!=`, qui servent aux tests.
- **`Jeu`** possède la grille et la règle, compte les itérations et sait si la grille est stable.
- **`FabriqueCellule`** associe un code de fichier (`'0'`, `'1'`...) à une fonction qui crée la bonne cellule. C'est le point d'entrée pour ajouter un type de cellule.
- **`GestionnaireFichier`** lit et écrit les grilles. Il demande à sa fabrique si un code est valide et quelle cellule créer ; pour écrire, il utilise `Cellule::versCaractere()`.
- **`IVue`** est l'interface commune aux vues : `afficher()`, `gererEvenements()`, `estOuverte()`, `terminer()`. **`VueConsole`** l'implémente : elle écrit un fichier par itération et, dans un terminal, anime la grille sur place. `VueGraphique` (SFML) l'implémentera en phase 4.
- **`Simulation`** contient la boucle principale : elle fait avancer le `Jeu` et prévient la vue. Elle ne connaît que `IVue`, pas la vue réelle.
- **`TestsUnitaires`** regroupe tous les tests (voir plus bas).

## Diagrammes

Les diagrammes correspondent au code actuel. 

### Diagramme de classes

![Diagramme de classes](docs/diagrammes/diagramme_classes.png)

### Diagramme de séquence

Il montre ce qui se passe quand on appelle `TestsUnitaires::testerGrille()` : le jeu est itéré n fois, chaque itération faisant les deux passes, puis on compare la grille obtenue à la grille attendue.

![Diagramme de séquence](docs/diagrammes/diagramme_sequence.png)

### Diagramme d'activité

Il détaille `Jeu::executer()` : les deux passes et la condition d'arrêt.

![Diagramme d'activité](docs/diagrammes/diagramme_activite.png)

## Choix de conception

- **La partie métier ne connaît pas l'affichage.** Rien dans `include/metier` ni `src/metier` n'inclut SFML ni n'écrit dans la console. On peut ainsi tout tester sans fenêtre. Les vues (`VueConsole`, puis `VueGraphique`) ne font que lire la grille, en lecture seule.
- **`std::unique_ptr` partout où il y a possession.** Le jeu possède sa grille et sa règle, la grille possède ses cellules, la cellule possède ses états. Aucun `delete` à écrire, donc pas de fuite mémoire.
- **Les erreurs sont signalées par des exceptions :**
  - `std::invalid_argument` pour une grille de dimension nulle, une cellule sans état ou un jeu sans grille ;
  - `std::out_of_range` pour une position hors de la grille. La vérification se fait dans `Grille::verifierPosition()`.
- **Les extensions sont prévues dès maintenant.** `compterVoisinesVivantes()`, `preparerEtatSuivant()` et `estObstacle()` sont virtuelles. Une `GrilleTorique` n'aura qu'à redéfinir le comptage des voisines, et une `CelluleObstacle` qu'à ignorer la règle.

## Tests

La fonction demandée par l'énoncé est :

```cpp
static bool TestsUnitaires::testerGrille(std::unique_ptr<Grille> initiale,
                                         const Grille& attendue,
                                         int nbIterations);
```

Elle fait évoluer la grille initiale `nbIterations` fois, puis la compare à la grille attendue. En cas d'échec, elle affiche les deux grilles pour qu'on voie tout de suite la différence.

Les 28 tests sont répartis en cinq groupes :

| Groupe | Ce qui est vérifié |
|---|---|
| Règle de Conway | naissance, survie, mort par isolement et par surpopulation |
| Grille | comptage des voisines (au centre, dans un coin), dimensions invalides, position hors grille, égalité de deux grilles |
| Motifs classiques | bloc immobile, blinker (1 et 2 itérations), cellule isolée, glider après 4 itérations, itération 1 de l'exemple de l'énoncé |
| Jeu | bloc détecté stable, oscillateur qui va jusqu'au maximum, arrêt anticipé sur grille stable, jeu sans grille refusé |
| Fabrique de cellules | codes par défaut, code inconnu refusé, code réécrit à l'identique, ajout d'un nouveau type, code déjà pris refusé |

**État des tests dans le dépôt :**

- Les **22 tests des phases 0 à 2** (règle, grille, motifs, jeu) sont bien présents dans `src/tests/TestsUnitaires.cpp` et passent tous.
- Les **6 tests de la fabrique de cellules** ont été ajoutés avec la correction des types de cellules.
- Les **12 tests de la partie fichiers** annoncés en phase 3 (fichier correct, aller-retour écriture/lecture, fins de ligne Windows, chaque cas d'erreur, nom du dossier de sortie) **ne sont pas dans le dépôt** : ils n'ont jamais été poussés. La lecture et l'écriture de fichiers ne sont donc vérifiées que par des essais manuels pour l'instant. Il faut les ajouter à `TestsUnitaires` (groupe « Fichiers »).

Pour ajouter un test de motif, on décrit les grilles ligne par ligne avec `grilleDepuis()` :

```cpp
verifier(testerGrille(grilleDepuis({"000", "111", "000"}),
                      *grilleDepuis({"010", "010", "010"}), 1),
         "le blinker en 3x3 pivote");
```

## Phase 3 – Mode console

### Ce qui est ajouté

- `src/io/GestionnaireFichier.h/.cpp`
  - `chargerGrille(chemin)` : lit la première ligne (lignes, colonnes) puis la matrice de 0 et 1.
  - `sauvegarderGrille(grille, chemin)` : écrit la grille au même format que l'entrée.
  - `creerDossierSortie(cheminEntree)` : crée `<nom_du_fichier>_out/` dans le dossier courant et y supprime les anciens `iteration_*.txt`.
  - `ErreurFichier` : exception levée pour toute erreur de fichier, avec un message qui donne le fichier, la ligne et la cause.
- `src/main.cpp` : `./jeu_de_la_vie <fichier> [mode] [nbIterations] [delaiMs]`
  - mode `console` par défaut, `graphique` refusé proprement pour l'instant ;
  - 100 itérations par défaut, arrêt anticipé si la grille devient stable ;
  - sorties dans `<nom>_out/iteration_1.txt`, `iteration_2.txt`, etc. ;
  - `delaiMs` : pause entre deux itérations (150 ms par défaut quand la grille est animée, 0 sinon).
- `Makefile` : nouvelle cible `jeu_de_la_vie` (`make` compile le jeu et les tests).
- Tests de la partie fichiers : **absents du dépôt** (voir la section « Tests »).

### Erreurs gérées

Chaque erreur donne un message clair et le programme s'arrête proprement (code de retour 1), sans planter.

| Cas | Exemple de message |
|---|---|
| fichier absent | impossible d'ouvrir le fichier "x.txt" : vérifiez le chemin et le nom du fichier |
| dossier au lieu d'un fichier | "exemples" est un dossier, pas un fichier de grille |
| fichier vide | le fichier "x.txt" est vide |
| première ligne invalide | x.txt, ligne 1 : la première ligne doit contenir deux entiers… |
| dimensions nulles ou négatives | x.txt, ligne 1 : les dimensions doivent être strictement positives |
| grille trop grande (> 1000) | x.txt, ligne 1 : grille trop grande (maximum 1000 x 1000) |
| mauvais nombre de valeurs | x.txt, ligne 3 : 2 valeur(s) au lieu de 3 annoncée(s) en première ligne |
| caractère invalide | x.txt, ligne 3 : valeur invalide "2" (colonne 2) : valeurs acceptées : 0, 1 |
| matrice incomplète | matrice incomplète dans "x.txt" : 2 ligne(s) trouvée(s) au lieu de 3 |
| ligne en trop | x.txt, ligne 4 : ligne en trop : la matrice devait faire 2 ligne(s) |
| mauvais arguments | usage affiché, ou message sur le mode, le nombre d'itérations ou le délai |

Les fins de ligne Windows (`\r\n`) et les lignes vides sont acceptées.

### Grille factice

Pas nécessaire : le noyau (`Grille`, `Jeu`, `RegleConway`) était déjà terminé et testé au moment de la phase 3. Le mode console utilise directement la vraie interface.

### Jalon

`./jeu_de_la_vie exemples/glider.txt console 4` produit `glider_out/iteration_1.txt` à `iteration_4.txt`.
Vérifié à la main : à l'itération 4, le glider a retrouvé sa forme de départ, décalé d'une case vers le bas et vers la droite.

## Corrections apportées après la phase 3

Objectif : que le code corresponde au diagramme de classes et aux attendus de l'énoncé avant d'attaquer la phase 4.

| Problème | Correction |
|---|---|
| La boucle du mode console était une fonction libre dans `main.cpp`, alors que le diagramme prévoit `Simulation`, `IVue` et `VueConsole` | Ajout de `IVue` (interface), `VueConsole` (implémentation) et `Simulation` (boucle). `main` se contente de lire les arguments et d'assembler les objets |
| Le lecteur n'acceptait que `0` et `1` : ajouter un type de cellule obligeait à le modifier | Ajout de `FabriqueCellule` ; `GestionnaireFichier` accepte tout code enregistré (principe ouvert/fermé) |
| `EtatCellule::versCaractere()` n'était jamais utilisée | L'écriture des fichiers passe par `Cellule::versCaractere()`, virtuelle, qui délègue à l'état |
| `GestionnaireFichier` n'avait que des méthodes `static`, alors que le diagramme le montre comme attribut de `VueConsole` | `chargerGrille()` et `sauvegarderGrille()` sont des méthodes d'objet (le gestionnaire possède sa fabrique) ; `VueConsole` a bien un attribut `gestionnaire` |
| `.h` et `.cpp` mélangés | Tous les `.h` dans `include/`, tous les `.cpp` dans `src/` |
| README : « en C », « sous WSL » | Corrigé : C++17, un membre sous WSL, l'autre sur VM Debian |

Ajout : en mode console, si la sortie est un terminal et que la grille tient à l'écran (60 × 100 au maximum), la grille est animée sur place grâce aux séquences ANSI `\033[2J` (effacer l'écran, une fois) et `\033[H` (curseur en haut à gauche, à chaque itération). Les fichiers `iteration_k.txt` sont toujours écrits. Si la sortie est redirigée vers un fichier, l'affichage redevient une ligne par itération.

## Ajouter un type de cellule

1. Créer la classe, par exemple `CelluleObstacle : public Cellule`, qui redéfinit `preparerEtatSuivant()`, `estObstacle()` et `versCaractere()` (qui renvoie son code, par exemple `'2'`).
2. L'enregistrer dans la fabrique utilisée par le gestionnaire de fichiers :

```cpp
FabriqueCellule fabrique;
fabrique.enregistrer('2', [] { return std::make_unique<CelluleObstacle>(); });
GestionnaireFichier gestionnaire(fabrique);
```

Rien d'autre ne change : ni `Grille`, ni `GestionnaireFichier`, ni les vues.
