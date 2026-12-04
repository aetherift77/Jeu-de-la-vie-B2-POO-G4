# Extension `--torique` : grille torique

Les bords opposés de la grille se touchent, comme sur un tore (un donut) : la colonne de droite est voisine de la colonne de gauche, la ligne du bas de la ligne du haut. Chaque cellule a donc toujours 8 voisines, même sur un bord.

```bash
./jeu_de_la_vie exemples/extensions/torique.txt graphique --torique
./jeu_de_la_vie exemples/extensions/torique.txt console 64 --torique
```

Dans l'exemple (16 × 16) :

- le **glider** sort par le bas à droite et réapparaît en haut à gauche. Il avance d'une case en diagonale toutes les 4 itérations : après 16 × 4 = **64 itérations**, la grille redevient exactement la grille de départ ;
- le **blinker** posé contre le bord gauche, à l'horizontale, déborde sur la colonne de droite.

Sans `--torique`, le même fichier donne un résultat différent : le glider s'écrase en bloc dans le coin.

L'option se combine avec les autres, par exemple `--torique --obstacles`.

## Fichiers de l'extension

| Fichier | Rôle |
|---|---|
| `include/extensions/torique/GrilleTorique.h`, `src/extensions/torique/GrilleTorique.cpp` | `GrilleTorique : public Grille` : redéfinit seulement `compterVoisinesVivantes()`, avec un modulo sur les indices |
| `include/extensions/torique/ExtensionTorique.h`, `src/extensions/torique/ExtensionTorique.cpp` | demande au gestionnaire de fichiers de créer une `GrilleTorique` au lieu d'une `Grille` |
| `src/tests/extensions/TestsTorique.cpp` | 6 tests (lancés par `make test`) |
| `exemples/extensions/torique.txt` | grille d'exemple |

Aucun fichier du programme de base n'a été modifié pour ajouter cette extension. `compterVoisinesVivantes()` était déjà virtuelle dans `Grille` : le calcul en deux passes, le `Jeu` et les vues fonctionnent avec une `GrilleTorique` sans le savoir (polymorphisme, principe de substitution de Liskov).

**Point technique** : en C++, `-1 % 16` vaut `-1`, pas `15`. On écrit donc `(l + dl + nbLignes) % nbLignes` pour toujours obtenir un indice valide.
