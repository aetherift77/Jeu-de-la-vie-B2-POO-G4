# Jeu-de-la-vie-B2-POO-G4
Le Projet POO du groupe 4, CESI Nancy
Implémentation en C++ (C++17) du jeu de la vie.

Le jeu se déroule sur une grille de cellules vivantes ou mortes. À chaque génération, toutes les cellules sont mises à jour en même temps selon le nombre de leurs voisines vivantes :

- une cellule morte avec exactement 3 voisines vivantes devient vivante ;
- une cellule vivante avec 2 ou 3 voisines vivantes reste vivante ;
- dans tous les autres cas, la cellule meurt (ou reste morte).

Chaque cellule a 8 voisines (horizontales, verticales et diagonales). Pour l'instant, les cases hors de la grille comptent comme mortes : les bords ne sont pas reliés entre eux.


## Compiler et lancer les tests

Il faut `g++` (ou `clang++`), `make` et la bibliothèque **SFML 2.5 ou 2.6** pour le mode graphique :

```bash
sudo apt-get install g++ make libsfml-dev
```

Vérifier la version installée : `dpkg -l | grep sfml` (il faut 2.5 ou 2.6 ; la 3.x a une autre interface).

Le binôme travaille sur deux environnements différents :

- l'un sous **WSL** (Linux intégré à Windows) ;
- l'autre sur une **VM Debian** (VirtualBox).

Le code n'utilise que du C++17 standard, une fonction POSIX (`isatty`) et SFML, disponibles dans les deux. Il doit compiler sans avertissement et passer tous les tests sur les deux machines avant chaque fusion dans `main`.

**Fenêtre graphique sous WSL** : sous Windows 11, WSL affiche directement les fenêtres Linux (WSLg). Sous Windows 10, il faut un serveur X (par exemple VcXsrv). Sur la VM Debian, il faut une session graphique et les Additions invité VirtualBox pour un affichage fluide.

```bash
make          # compile le jeu (./jeu_de_la_vie) et les tests (./tests_unitaires)
make test     # compile puis lance les tests
make clean    # supprime build/, les exécutables et les dossiers *_out
```

Si tout va bien, `make test` se termine par :

```
54 test(s) reussi(s), 0 echec(s)
```

Ce nombre augmente avec chaque extension installée (voir « Extensions ») : 75 avec les trois.

## Lancer le jeu

```bash
./jeu_de_la_vie <fichier> [mode] [nbIterations] [delaiMs] [--extension...]

./jeu_de_la_vie exemples/glider.txt                      # console, 100 itérations max
./jeu_de_la_vie exemples/glider.txt console 4            # console, 4 itérations
./jeu_de_la_vie exemples/canon_gosper.txt graphique      # fenêtre SFML
./jeu_de_la_vie exemples/canon_gosper.txt graphique 1000 30   # 1000 itérations max, 30 ms entre deux
```

| Argument | Rôle | Par défaut |
|---|---|---|
| `fichier` | grille de départ | obligatoire |
| `mode` | `console` ou `graphique` | `console` |
| `nbIterations` | nombre maximal d'itérations (entier > 0) | 100 |
| `delaiMs` | pause entre deux itérations, en ms | graphique : 100 ; console animée : 150 ; sinon 0 |
| `--extension` | active une extension (voir « Extensions ») ; plusieurs possibles | aucune |

Lancé sans argument, le programme affiche son aide, avec la liste des extensions installées.

**Mode console** : une sortie par itération dans `<nom_du_fichier>_out/iteration_<k>.txt`. Si la sortie est un terminal et que la grille tient dans sa fenêtre (2 lignes de plus que la grille, 2 colonnes par case), la grille est aussi animée dans le terminal. Sinon, une ligne s'affiche par itération : agrandissez la fenêtre du terminal pour voir l'animation.

**Mode graphique** : la simulation démarre dès l'ouverture de la fenêtre.

| Touche | Action |
|---|---|
| Espace | pause / reprise |
| Haut | plus rapide (délai divisé par 2, 10 ms minimum) |
| Bas | plus lent (délai multiplié par 2, 2000 ms maximum) |
| N | une itération (en pause) |
| Échap | quitter |

Le titre de la fenêtre affiche l'itération, le délai et l'état (PAUSE, STABLE, TERMINE). Quand la grille est stable ou que le maximum est atteint, la fenêtre reste ouverte sur la dernière grille jusqu'à Échap.

![Mode graphique : canon de Gosper](docs/capture_graphique.png)

`make test` renvoie un code d'erreur dès qu'un test échoue, ce qui permet de s'en servir dans un script.


## Arborescence

```
include/            tous les fichiers d'en-tête (.h), un dossier par module
  metier/             logique du jeu (aucune dépendance à l'affichage ni à SFML)
  io/                 lecture et écriture des fichiers
  ihm/                vues : console, graphique (SFML)
  controle/           Simulation, qui pilote le jeu et la vue
  tests/              TestsUnitaires
  extensions/         socle des extensions (Extension, RegistreExtensions, ContexteExtensions)
    obstacles/          extension --obstacles
    torique/            extension --torique
    motifs/             extension --motifs
src/                tous les fichiers source (.cpp), même découpage, plus main.cpp
  tests/extensions/   tests de chaque extension
exemples/           grilles d'exemple
  extensions/         grilles d'exemple des extensions
docs/diagrammes/    diagrammes UML
docs/extensions/    une page par extension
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
- **`IVue`** est l'interface commune aux vues : `afficher()`, `gererEvenements()`, `estOuverte()`, `terminer()`. **`VueConsole`** l'implémente : elle écrit un fichier par itération et, dans un terminal, anime la grille sur place. **`VueGraphique`** l'implémente aussi : elle dessine la grille dans une fenêtre SFML et traduit le clavier en ordres pour la `Simulation`. C'est la seule classe du projet qui dépend de SFML.
- **`Simulation`** contient la boucle principale : elle fait avancer le `Jeu` au rythme du délai, gère la pause et le pas à pas, et prévient la vue. Elle ne connaît que `IVue`, pas la vue réelle.
- **`ActionClavier`** associe une lettre, une description et une action. `VueGraphique` exécute ces actions sans savoir ce qu'elles font : c'est ainsi que les extensions ajoutent des touches.
- **`Extension`**, **`RegistreExtensions`** et **`ContexteExtensions`** forment le socle des extensions : chaque extension implémente `Extension`, s'inscrit dans le registre et règle le contexte (types de cellules, type de grille, touches, arrêt sur grille stable). Voir la section « Extensions ».
- **`TestsUnitaires`** regroupe tous les tests (voir plus bas).

## Diagrammes

Les diagrammes correspondent au code actuel. Les sources PlantUML (`.puml`) sont à côté des images : `plantuml -tpng docs/diagrammes/*.puml` les régénère.

### Diagramme de classes

![Diagramme de classes](docs/diagrammes/diagramme_classes.png)

### Diagramme de classes des extensions

![Diagramme de classes des extensions](docs/diagrammes/diagramme_extensions.png)

### Diagramme de séquence : lancement et boucle de simulation

Il montre le déroulé complet d'une exécution en mode graphique : chargement du fichier, création de la vue, du jeu et de la simulation, puis la boucle (événements clavier, itération en deux passes, affichage) jusqu'à la fin. Le mode console suit le même déroulé avec `VueConsole`.

![Diagramme de séquence de la simulation](docs/diagrammes/diagramme_sequence_simulation.png)

### Diagramme de séquence : test unitaire

Il montre ce qui se passe quand on appelle `TestsUnitaires::testerGrille()` : le jeu est itéré n fois, chaque itération faisant les deux passes, puis on compare la grille obtenue à la grille attendue.

![Diagramme de séquence](docs/diagrammes/diagramme_sequence.png)

### Diagramme d'activité : exécution du programme

Il décrit le programme de bout en bout : vérification des arguments et du fichier, choix de la vue, boucle de simulation (pause, délai, deux passes) et fin.

![Diagramme d'activité du programme](docs/diagrammes/diagramme_activite_programme.png)

### Diagramme d'activité : `Jeu::executer()`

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

Les 54 tests du programme de base sont répartis en huit groupes :

| Groupe | Ce qui est vérifié |
|---|---|
| Règle de Conway | naissance, survie, mort par isolement (0 et 1 voisine) et par surpopulation (4 et 8 voisines) |
| Grille | comptage des voisines (au centre, dans un coin), dimensions invalides, position hors grille, égalité de deux grilles |
| Motifs classiques | bloc immobile, blinker (1 et 2 itérations), cellule isolée, glider après 4 itérations, itération 1 de l'exemple de l'énoncé |
| Jeu | bloc détecté stable, oscillateur qui va jusqu'au maximum, arrêt anticipé sur grille stable, jeu sans grille refusé |
| Fabrique de cellules | codes par défaut, code inconnu refusé, code réécrit à l'identique, ajout d'un nouveau type, code déjà pris refusé |
| Simulation | arrêt au maximum, arrêt sur grille stable, arrêt quand la vue est fermée, pause, délai négatif refusé, simulation sans vue refusée |
| Lecture et écriture de fichiers | fichier correct, aller-retour écriture/lecture, fins de ligne Windows, chaque cas d'erreur, nom du dossier de sortie |
| Socle des extensions | registre (option retrouvée, doublon refusé), contexte modifié par une extension, créateur de grille, cellule posée qui relance une grille stable, simulation sans arrêt sur stabilité |

Les tests des extensions sont dans `src/tests/extensions/`, un fichier par extension. Chacun s'inscrit lui-même avec `TestsUnitaires::enregistrerTestsExtension()` : `make test` les lance après les autres, sous le titre `[extension] ...`.

Les tests de `Simulation` utilisent une **vue factice** (`VueFactice`, dans `src/tests/TestsUnitaires.cpp`) qui implémente `IVue` sans rien afficher et compte les appels. C'est possible parce que `Simulation` ne dépend que de l'interface `IVue` : on peut lui donner n'importe quelle vue.

**État des tests dans le dépôt :**

- Les **22 tests des phases 0 à 2** (règle, grille, motifs, jeu) sont bien présents dans `src/tests/TestsUnitaires.cpp` et passent tous.
- Les **6 tests de la fabrique de cellules** ont été ajoutés avec la correction des types de cellules.
- En phase 5, **8 tests** ont été ajoutés : 2 pour la règle (0 et 8 voisines) et 6 pour `Simulation`.
- Les **12 tests de la partie fichiers** ont été ajoutés après la phase 5 (branche `tests-fichiers`).
- Le socle des extensions a ajouté **6 tests**, et chaque extension apporte les siens : 7 pour les obstacles, 6 pour la grille torique, 8 pour les motifs.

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
  - mode `console` par défaut (le mode `graphique` est arrivé en phase 4) ;
  - 100 itérations par défaut, arrêt anticipé si la grille devient stable ;
  - sorties dans `<nom>_out/iteration_1.txt`, `iteration_2.txt`, etc. ;
  - `delaiMs` : pause entre deux itérations (150 ms par défaut quand la grille est animée, 0 sinon).
- `Makefile` : nouvelle cible `jeu_de_la_vie` (`make` compile le jeu et les tests).
- Tests de la partie fichiers : 12 tests, ajoutés ensuite par la branche `tests-fichiers` (groupe « Lecture et écriture de fichiers », voir la section « Tests »).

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

Rien d'autre ne change : ni `Grille`, ni `GestionnaireFichier`, ni les vues. C'est exactement ce que fait l'extension `--obstacles` (voir « Extensions »).

## Phase 4 – Mode graphique

- **`VueGraphique`** (`include/ihm/VueGraphique.h`, `src/ihm/VueGraphique.cpp`) implémente `IVue` avec SFML :
  - toutes les cases vivantes sont dessinées en un seul appel (`sf::VertexArray`), pour rester fluide sur les grandes grilles ;
  - la taille des cases s'adapte à la grille (fenêtre d'environ 800 px, cases de 1 à 20 px) ;
  - le clavier est traduit en ordres pour la `Simulation` : `basculerPause()`, `setDelai()`, `demanderUnPas()`.
- **`Simulation`** gère maintenant la pause et le pas à pas. Elle ne bloque plus pendant tout le délai : elle rend la main à la vue au moins toutes les 10 ms, pour que la fenêtre réagisse tout de suite au clavier, même avec un long délai.
- **`main`** choisit la vue dans une seule fonction, `creerVue()` : c'est le seul endroit qui connaît `VueConsole` et `VueGraphique`.
- **Makefile** : SFML n'est lié qu'au programme `jeu_de_la_vie`. Les tests compilent toujours sans SFML.

**Jalon** : `exemples/glider.txt` doit donner la même évolution en console et en graphique. C'est garanti par construction, puisque les deux modes utilisent la même `Simulation` et le même `Jeu` ; pour le montrer à l'oral, le pas à pas (Espace puis N) permet de comparer la fenêtre itération par itération avec les fichiers `glider_out/iteration_k.txt`.

## Phase 5 – Qualité (sans les extensions)

| Vérification | Résultat |
|---|---|
| Avertissements (`-Wall -Wextra -pedantic`, g++ et clang++) | aucun |
| Fuites mémoire (`valgrind --leak-check=full` sur les tests et sur le mode console) | 0 erreur, 0 octet perdu |
| Tests unitaires | 36 réussis, 0 échec à la fin de la phase 5 (75 aujourd'hui, avec les tests de fichiers et des extensions) |
| Grande grille en graphique (délai 0) | 200 × 200 : environ 120 itérations/s ; 500 × 500 : environ 30 itérations/s |
| Grande grille en console | 1000 × 1000 : environ 0,15 s par itération |
| Relecture SOLID | voir ci-dessous |

Les vitesses en graphique ont été mesurées sur un écran virtuel, sans carte graphique : elles sont plus élevées sur une vraie machine.

**Relecture SOLID**

- **S** (responsabilité unique) : `Grille` stocke et calcule, `GestionnaireFichier` lit et écrit, chaque vue affiche, `Simulation` orchestre, `main` assemble.
- **O** (ouvert/fermé) : une nouvelle règle (sous-classe de `Regle`), un nouveau type de cellule (enregistré dans `FabriqueCellule`) ou une nouvelle vue (implémentation de `IVue`) s'ajoutent sans modifier le code existant.
- **L** (substitution de Liskov) : `VueConsole`, `VueGraphique` et la vue factice des tests sont interchangeables pour `Simulation`.
- **I** (ségrégation des interfaces) : `IVue` a quatre méthodes, toutes utiles aux deux vues. `VueConsole::gererEvenements()` est vide, puisque la console n'a pas d'interaction.
- **D** (inversion des dépendances) : `Simulation` dépend de `IVue`, `Jeu` dépend de `Regle`, et seule `main` connaît les classes concrètes.

**Limites connues, à savoir expliquer à l'oral**

- `Regle::calculerEtatSuivant()` crée un nouvel objet état par cellule à chaque génération. C'est correct et sans fuite, mais c'est ce qui limite la vitesse sur les très grandes grilles. Amélioration possible : partager une seule instance par état (patron Poids-mouche / Flyweight).
- `Jeu::executer()` n'est utilisée que par les tests : la boucle du programme est dans `Simulation::lancer()`, pour pouvoir afficher entre deux itérations.

**À faire par le binôme avant le rendu** : la relecture croisée du code, puis l'étiquette de version une fois tout fusionné dans `main` :

```bash
git tag -a v1.0 -m "Version rendue"
git push origin v1.0
```

## Extensions

Les trois bonus de l'énoncé sont des **extensions** : elles sont désactivées par défaut, et on les active en ajoutant leur option à la fin de la commande. Elles se combinent.

| Option | Extension | Documentation |
|---|---|---|
| `--obstacles` | cellules obstacles qui ne changent jamais (codes `2` et `3` dans les fichiers) | [docs/extensions/obstacles.md](docs/extensions/obstacles.md) |
| `--torique` | grille torique : les bords opposés se touchent | [docs/extensions/torique.md](docs/extensions/torique.md) |
| `--motifs` | en mode graphique, poser des motifs pré-programmés au clavier, sous la souris | [docs/extensions/motifs.md](docs/extensions/motifs.md) |

```bash
./jeu_de_la_vie exemples/extensions/obstacles.txt graphique --obstacles
./jeu_de_la_vie exemples/extensions/torique.txt graphique --torique
./jeu_de_la_vie exemples/extensions/vide_50x80.txt graphique 100000 --motifs
./jeu_de_la_vie exemples/extensions/obstacles.txt graphique --obstacles --torique
```

Une option inconnue est refusée avec un message. `./jeu_de_la_vie` sans argument liste les extensions réellement compilées.

### Comment elles sont séparées du programme de base

- **Dossiers séparés** : chaque extension a son dossier `include/extensions/<nom>/` et `src/extensions/<nom>/`, ses tests dans `src/tests/extensions/`, ses exemples dans `exemples/extensions/` et sa page dans `docs/extensions/`.
- **Inscription automatique** : chaque extension implémente l'interface `Extension` (`option()`, `description()`, `configurer()`). Son `.cpp` contient une ligne `static const EnregistrementExtension<...> inscription;` qui l'ajoute au `RegistreExtensions` au démarrage. `main` ne connaît aucune extension par son nom : il cherche l'option dans le registre.
- **Points d'accroche du programme de base** : une extension ne modifie aucune classe, elle règle un `ContexteExtensions` avant le chargement de la grille :
  - `fabrique` : les codes de cellule acceptés dans les fichiers (utilisé par `--obstacles`) ;
  - `createurGrille` : la classe de grille créée au chargement (utilisé par `--torique`) ;
  - `actionsClavier` : des touches supplémentaires en mode graphique (utilisé par `--motifs`) ;
  - `arretSurStabilite` : continuer même si la grille est stable (utilisé par `--motifs`).
- **Ajouter ou retirer une extension** : il suffit d'ajouter ou de supprimer ses fichiers. Le Makefile compile tout ce qui se trouve dans `src/extensions/`.

C'est le principe ouvert/fermé (le O de SOLID) appliqué au programme entier : le programme est ouvert à de nouvelles fonctionnalités sans qu'on modifie son code.

### Correction associée : l'animation console

L'animation en console vérifie maintenant la taille réelle de la fenêtre du terminal (`ioctl` avec `TIOCGWINSZ`), au lieu d'une limite fixe de 60 × 100. Avant, dans un terminal trop petit, les grilles s'empilaient au lieu de s'afficher les unes par-dessus les autres.
