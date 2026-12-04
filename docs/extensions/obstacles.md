# Extension `--obstacles` : cellules obstacles

Des cellules dont l'état ne change jamais pendant la simulation.

| Code dans le fichier | Cellule | Effet |
|---|---|---|
| `2` | obstacle mort | reste morte ; ne compte pas comme voisine |
| `3` | obstacle vivant | reste vivante ; compte comme une voisine vivante |

Sans l'option, un fichier qui contient `2` ou `3` est refusé avec un message clair.

```bash
./jeu_de_la_vie exemples/extensions/obstacles.txt graphique --obstacles
./jeu_de_la_vie exemples/extensions/obstacles.txt console 40 --obstacles
```

![Obstacles en mode graphique](capture_obstacles.png)

Dans l'exemple, un glider descend vers un mur d'obstacles morts, avec une colonne d'obstacles vivants sur le côté. En graphique, les obstacles vivants sont rouges et les obstacles morts rouge sombre. En console animée, ils s'affichent avec leur code (`2` ou `3`). Dans les fichiers `iteration_k.txt`, ils gardent leur code.

## Fichiers de l'extension

| Fichier | Rôle |
|---|---|
| `include/extensions/obstacles/CelluleObstacle.h`, `src/extensions/obstacles/CelluleObstacle.cpp` | `CelluleObstacle : public Cellule` : redéfinit `preparerEtatSuivant()` (ne fait rien), `estObstacle()` et `versCaractere()` |
| `include/extensions/obstacles/ExtensionObstacles.h`, `src/extensions/obstacles/ExtensionObstacles.cpp` | enregistre les codes `2` et `3` dans la `FabriqueCellule` du contexte |
| `src/tests/extensions/TestsObstacles.cpp` | 7 tests (lancés par `make test`) |
| `exemples/extensions/obstacles.txt` | grille d'exemple |

Aucun fichier du programme de base n'a été modifié pour ajouter cette extension : c'est le principe ouvert/fermé. La règle de Conway ne sait même pas que les obstacles existent : c'est la cellule elle-même qui refuse de changer (polymorphisme sur `preparerEtatSuivant()`).
