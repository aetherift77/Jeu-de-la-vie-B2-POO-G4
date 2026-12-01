# Jeu-de-la-vie-B2-POO-G4
Le Projet POO du groupe 4, CESI Nancy
Implémentation en C du jeu de la vie 

Le jeu se déroule sur une grille de cellules vivantes ou mortes. À chaque génération, toutes les cellules sont mises à jour en même temps selon le nombre de leurs voisines vivantes :

- une cellule morte avec exactement 3 voisines vivantes devient vivante ;
- une cellule vivante avec 2 ou 3 voisines vivantes reste vivante ;
- dans tous les autres cas, la cellule meurt (ou reste morte).

Chaque cellule a 8 voisines (horizontales, verticales et diagonales). Pour l'instant, les cases hors de la grille comptent comme mortes : les bords ne sont pas reliés entre eux.


## Compiler et lancer les tests

Il faut `g++`  et `make`. 

```bash
make test     # compile puis lance les tests
make clean    # supprime build/ et les exécutables
```

On travaille sous WSL (ou Linux). Si tout va bien, la sortie se termine par :

```
22 test(s) reussi(s), 0 echec(s)
```

`make test` renvoie un code d'erreur dès qu'un test échoue, ce qui permet de s'en servir dans un script.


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

Les fichiers du dossier `exemples/` serviront à tester le programme principal en phase 3.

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

- **La partie métier ne connaît pas l'affichage.** Rien dans `src/metier` n'inclut SFML ni n'écrit dans la console. On peut ainsi tout tester sans fenêtre, et les vues console et graphique de la phase 3 viendront simplement lire la grille.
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

Les 22 tests sont répartis en quatre groupes :

| Groupe | Ce qui est vérifié |
|---|---|
| Règle de Conway | naissance, survie, mort par isolement et par surpopulation |
| Grille | comptage des voisines (au centre, dans un coin), dimensions invalides, position hors grille, égalité de deux grilles |
| Motifs classiques | bloc immobile, blinker (1 et 2 itérations), cellule isolée, glider après 4 itérations, itération 1 de l'exemple de l'énoncé |
| Jeu | bloc détecté stable, oscillateur qui va jusqu'au maximum, arrêt anticipé sur grille stable, jeu sans grille refusé |

Pour ajouter un test de motif, on décrit les grilles ligne par ligne avec `grilleDepuis()` :

```cpp
verifier(testerGrille(grilleDepuis({"000", "111", "000"}),
                      *grilleDepuis({"010", "010", "010"}), 1),
         "le blinker en 3x3 pivote");
```

