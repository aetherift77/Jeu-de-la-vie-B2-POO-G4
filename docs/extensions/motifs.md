# Extension `--motifs` : constructions pré-programmées au clavier

En mode graphique, une lettre pose un motif connu **sous la souris**. Si la souris est hors de la fenêtre, le motif est posé au centre de la grille.

| Touche | Motif | Comportement |
|---|---|---|
| G | glider | se déplace en diagonale |
| B | blinker | oscille (période 2) |
| V | vaisseau léger | se déplace à l'horizontale |
| P | pulsar | oscille (période 3) |
| R | R-pentomino | 5 cellules qui évoluent pendant plus de 1000 itérations |
| C | canon de Gosper | tire un nouveau glider toutes les 30 itérations |

```bash
./jeu_de_la_vie exemples/extensions/vide_50x80.txt graphique 100000 --motifs
```

![Motifs posés au clavier](capture_motifs.png)

Les touches de base restent les mêmes (Espace, Haut, Bas, N, Échap) ; la liste des touches de l'extension s'affiche dans le terminal au lancement. On peut poser des motifs **en pause** : ils apparaissent tout de suite, et la simulation repart à la reprise.

Avec cette option, la simulation **ne s'arrête plus quand la grille est stable**, puisqu'on peut toujours la relancer en ajoutant un motif. Elle s'arrête au nombre maximal d'itérations ou à la fermeture de la fenêtre : pensez à donner un grand `nbIterations`.

Les cases d'un motif qui sortent de la grille sont ignorées. Avec `--obstacles`, un motif n'écrase jamais un obstacle.

En mode console, l'option n'a aucun effet (il n'y a pas de clavier) : un message le signale.

## Fichiers de l'extension

| Fichier | Rôle |
|---|---|
| `include/extensions/motifs/Motif.h`, `src/extensions/motifs/Motif.cpp` | un motif : nom, touche, cellules ; `placer()` le pose centré sur une case, via `Simulation::placerCellule()` |
| `include/extensions/motifs/BibliothequeMotifs.h`, `src/extensions/motifs/BibliothequeMotifs.cpp` | les 6 motifs disponibles, dessinés en texte |
| `include/extensions/motifs/ExtensionMotifs.h`, `src/extensions/motifs/ExtensionMotifs.cpp` | ajoute une `ActionClavier` par motif et désactive l'arrêt sur grille stable |
| `src/tests/extensions/TestsMotifs.cpp` | 8 tests (lancés par `make test`) |
| `exemples/extensions/vide_50x80.txt` | grille vide pour poser des motifs |

Aucun fichier du programme de base n'a été modifié pour ajouter cette extension. `VueGraphique` exécute des `ActionClavier` sans savoir ce qu'elles font : elle ne connaît pas la classe `Motif`.

**Ajouter un motif** : une entrée de plus dans `BibliothequeMotifs.cpp`, avec un nom, une lettre libre (pas N) et son dessin (`#` = vivante, `.` = vide).
