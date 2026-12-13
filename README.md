# Révision-Labo-test2

# Labo d'entraînement — **PRÉPARATION LABO NOTÉ N°2**

| | |
|---|---|
| **Durée** | 2 × 45 min (1h30) |
| **Conditions** | Individuel, **sans aide extérieure ni assistant conversationnel (LLM)** |
| **Fourni** | C Reference Card, brouillon, squelette (`meteo.h`, `meteo.c`, `labo_train.c`) |
| **Prérequis** | Labos 03–16 |
| **Matière** | E/S robustes (`EOF`), `argc`/`argv`, `srand`/`rand`, passage par adresse (`NULL`), modules (`.h`/`.c`), `math.h`, tableaux 1D et 2D |
| **Hors programme** | Chaînes de caractères (`fgets`, `string.h` — Labo 17) |

---

## Sujet — Station thermique (`THERMAL LAB`)

Vous développez un outil console d'analyse d'une grille de capteurs thermiques **3 × 4** (températures entières en °C). Le projet est organisé en **trois fichiers**, tous à la racine du dépôt :

```
train-test2/
├── meteo.h        interface du module (fournie)
├── meteo.c        implementation du module (aucun printf, pas de stdio.h)
└── labo_train.c   programme principal (menu, saisies, affichages)
```

> Rappel du labo 01 : **le code est en anglais** — identificateurs, commentaires et messages affichés. Seul cet énoncé est en français.

---

## Cahier des charges

### CDC-1 — Ligne de commande, graine et menu (6 points : 2 tests + 4 lecture)

- `main(int argc, char *argv[])` initialise `srand` **une seule fois**, au tout début du programme :

```c
if (argc > 1) {
    srand((unsigned)atoi(argv[1]));
} else {
    srand(DEFAULT_SEED);
}
```

- Le menu se réaffiche après chaque opération jusqu'au choix `0` :

```
=========== THERMAL LAB ===========
  1 - Fill grid with random values
  2 - Load demonstration grid
  3 - Show grid with totals
  4 - Transpose grid
  5 - Grid extremes and safe ratio
  6 - Analyse a row (1D stats & sort)
  0 - Quit
===================================
Your choice [0..6] : 
```

- Toute saisie d'entier passe par `read_int(const char *prompt, int min, int max, int *value)` :
  - affiche l'invite `prompt [min..max] : ` ;
  - vide systématiquement le tampon d'entrée ;
  - redemande avec `Invalid input, try again.` si la saisie est non numérique ou hors bornes ;
  - retourne **`1`** (`READ_OK`) si une valeur valide a été lue, et **`0`** (`READ_EOF`) en fin d'entrée (`EOF`).
- Sur `READ_EOF`, `main` affiche `Unexpected end of input.` sur `stderr` et termine avec le code **`1`**.
- Le choix `0` affiche `Goodbye.` et termine avec le code **`0`**.
- Tant qu'aucune grille n'a été chargée (options 1 ou 2), les options `3` à `6` affichent `No grid loaded.` et rien d'autre.

### CDC-2 — Remplissage et affichage 2D avec totaux (10 points : 5 tests + 5 lecture)

- **Option 1 (`meteo_fill_random`)** : remplit la grille `3 × 4` avec des entiers dans `[-10..40]`, puis affiche `Random grid generated (3 x 4).`.
- **Option 2 (`meteo_fill_demo`)** : charge la grille de démonstration écrite en dur, puis affiche `Demonstration grid loaded (3 x 4).` :

```
 12  -5  28  15
 -2  34  10  -8
 20  15  -5  22
```

- **Option 3 (`print_grid`)** : affiche la grille alignée avec totaux de lignes (`meteo_row_sum`), totaux de colonnes (`meteo_col_sum`) et contrôle de cohérence (`meteo_total_sum` réutilisant `meteo_row_sum` — **DRY**) :

```
     |   C0   C1   C2   C3 | TOTAL
-----+---------------------+------
L0   |   12   -5   28   15 |    50
L1   |   -2   34   10   -8 |    34
L2   |   20   15   -5   22 |    52
-----+---------------------+------
TOT  |   30   44   33   29 |   136
Check: rows 136, columns 136  [COHERENT]
```

Gabarits : préfixe de ligne sur 5 caractères (`L%-4d|`, `%-5s|`), cellule `%*d` (largeur 5), total ` |%*d\n` (largeur 6). Les en-têtes et filets sont tracés par des boucles sur `NB_COLS`.

### CDC-3 — Transposition non carrée (8 points : 4 tests + 4 lecture)

- **Option 4 (`meteo_transpose` + `print_transposed`)** : affiche la grille originale puis sa transposée **4 × 3** stockée dans une seconde matrice `int transposed[NB_COLS][NB_ROWS]` déclarée dans `main` :

```
--- ORIGINAL (3 x 4) ---
     |   C0   C1   C2   C3 | TOTAL
...
--- TRANSPOSED (4 x 3) ---
     |   C0   C1   C2
-----+---------------
L0   |   12   -2   20
L1   |   -5   34   15
L2   |   28   10   -5
L3   |   15   -8   22
```

### CDC-4 — Passage par adresse, `NULL` et division sécurisée (8 points : 3 tests + 5 lecture)

- **Option 5** :
  - `meteo_min_max` parcourt la grille en une seule passe (initialisation sur `m[0][0]` **avant** les boucles, comparaisons strictes `<` et `>` pour conserver la première occurrence) et retourne les 6 résultats par adresse. Tous les pointeurs sont vérifiés non nuls en début de fonction.
  - `meteo_safe_divide` vérifie `result == NULL || fabs(den) < METEO_EPSILON` : en cas d'erreur, retourne `0` **sans modifier** `*result` ; sinon écrit `*result = num / den` et retourne `1`.
  - Dans `main`, initialiser `double ratio = -1.0;` avant l'appel. Sortie sur la grille de démonstration :

```
Maximum       :   34  at (L1, C1)
Minimum       :   -8  at (L1, C3)
Ratio max/min : -4.25 (status 1)
```

  - Si la division est impossible (statut `0`), afficher :

```
Ratio max/min : unchanged (-1.00) (status 0)
```

Gabarits : `"Maximum       : %4d  at (L%d, C%d)\n"`, `"Minimum       : %4d  at (L%d, C%d)\n"`.

### CDC-5 — Extraction 1D, statistiques `math.h` et tri sur place (8 points : 4 tests + 4 lecture)

- **Option 6** : demande un numéro de ligne via `read_int("Row index", 0, NB_ROWS - 1, &row)`, extrait cette ligne dans `double row_data[NB_COLS]` (`meteo_extract_row`), calcule :
  - la moyenne (`meteo_array_mean`, retourne `0.0` si `n <= 0`) ;
  - l'écart-type **de population** (`meteo_array_std_dev`, divise par `n` ; la moyenne est calculée **une seule fois** avant la boucle) ;
  - le tri croissant **sur place** (`meteo_sort_ascending`, sélection ou bulles écrit à la main).
- Sortie pour la ligne `0` de la grille de démonstration :

```
--- ROW 0 ANALYSIS ---
Sorted :  -5.00  12.00  15.00  28.00
Mean   :  12.50
StdDev :  11.76
```

Gabarits : chaque élément trié avec `" %6.2f"`, puis `"Mean   : %6.2f\n"` et `"StdDev : %6.2f\n"`.

---

## Contraintes techniques

- `meteo.c` ne contient **aucun** `printf` et n'inclut pas `<stdio.h>` (inclut `<stddef.h>`, `<stdlib.h>`, `<math.h>`).
- `labo_train.c` ne contient **aucune** formule de calcul (somme, moyenne, écart-type, tri, transposition).
- Aucune variable ni matrice globale : `grid`, `transposed` et `loaded` sont déclarés dans `main`, **avant** la boucle `while (running)`.
- Tout tableau passé en lecture seule est déclaré `const`.
- Tout pointeur reçu en paramètre dans `meteo.c` est testé `!= NULL`.
- Toute comparaison de `double` passe par `METEO_EPSILON` (`fabs(...) < METEO_EPSILON`), jamais `==`.
- Au plus **3 niveaux d'imbrication** par fonction (hors boucle du menu et `switch`).
- Compilation `-std=c2x -Wall -Wextra` sans aucun avertissement.

## Codes de sortie

| Code | Situation |
|---:|---|
| 0 | Sortie normale par le choix `0`, après `Goodbye.` |
| 1 | Fin d'entrée prématurée (`EOF`), après `Unexpected end of input.` sur `stderr` |

## Compilation et exécution

```bash
make                    # compile meteo.c + labo_train.c -> ./app
./app                   # graine par defaut (42)
./app 7                 # graine 7
make warnings           # verifie 0 avertissement
make test               # lance tous les tests Baygon (niveaux 1 a 4)
make test LEVEL=1       # lance uniquement 1-fonctionnel.yaml
```

Les tests sont répartis en quatre fichiers dans `tests/`, à faire passer **dans l'ordre** :

| Fichier | Ce qu'il vérifie |
|---|---|
| `1-fonctionnel.yaml` | les exemples de l'énoncé (grille de démonstration) |
| `2-limites.yaml` | grille non chargée, saisies invalides, graine en argument |
| `3-erreurs-typiques.yaml` | portée du tableau dans le menu, `srand` unique, préservation de l'originale |
| `4-qualite.yaml` | sortie propre (code 0) et fin d'entrée `EOF` (code 1 + `stderr`) |

> **Attention** : Baygon compare la sortie **au caractère près**. Les invites, filets, largeurs de colonnes et messages sont impératifs.

## Stratégie conseillée (1h30)

| Temps | Activité |
|---|---|
| 0–15 min | `read_int`, `argc`/`argv` (`srand`), boucle du menu et garde `No grid loaded.` |
| 15–35 min | CDC-2 : `meteo_fill_demo`, `meteo_fill_random`, sommes et `print_grid` |
| 35–50 min | CDC-3 : `meteo_transpose` et `print_transposed` |
| 50–65 min | CDC-4 : `meteo_min_max` et `meteo_safe_divide` (contrôles `NULL`) |
| 65–80 min | CDC-5 : extraction 1D, `meteo_array_mean`, `meteo_array_std_dev`, `meteo_sort_ascending` |
| 80–90 min | Relecture, `make warnings` et `make test` au vert |

## Qualité (10 points, 20 % de la note : 2 tests + 8 lecture)

| Rubrique | Exigence | |
|---|---|---|
| Comportement | Code `0` au choix `0`, code `1` + `stderr` sur `EOF` (test) | 1 pt |
| Compilation | Compile avec `-std=c2x -Wall -Wextra` (test) | 1 pt |
| | Un avertissement à la compilation (test) | −1 pt |
| Qualité du code source | Indentation et style d'accolades cohérents | 1 pt |
| | Noms explicites en anglais, préfixe `meteo_` dans le module | 1 pt |
| | Aucun nombre magique : dimensions, bornes, graine, largeurs, choix du menu | 2 pts |
| | Au plus 3 niveaux d'imbrication par fonction | 1 pt |
| | Portée réduite au minimum, tableaux déclarés avant le `while`, aucune globale | 1 pt |
| | Types appropriés (`int`, `double`, `const`, pointeurs) | 1 pt |
| | Commentaires utiles (pourquoi population, pourquoi `<`/`>`, rôle de `NULL`) | 1 pt |
| | Code mort, mis en commentaire ou inutile | −1 pt |

## Barème récapitulatif

| Partie | Tests automatiques | Lecture du code | Total |
|---|---:|---:|---:|
| CDC-1 Ligne de commande, graine et menu | 2 | 4 | 6 |
| CDC-2 Remplissage et affichage 2D | 5 | 5 | 10 |
| CDC-3 Transposition non carrée | 4 | 4 | 8 |
| CDC-4 Passage par adresse, `NULL`, division sécurisée | 3 | 5 | 8 |
| CDC-5 Extraction 1D, stats `math.h` et tri sur place | 4 | 4 | 8 |
| Qualité (20 %) | 2 | 8 | 10 |
| **Total** | **20** (40 %) | **30** (60 %) | **50** |

Note = 1 + 5 × (points obtenus / 50), arrondie au dixième.

## Erreurs typiques

- Déclarer `int grid[NB_ROWS][NB_COLS]` *à l'intérieur* du `while (running)` : la grille est perdue à chaque tour de menu.
- Inverser les codes de retour de `read_int` (`0` = succès au lieu de `1` = succès) : casse les tests `EOF`.
- Oublier le test `ptr == NULL` en tête de `meteo_min_max` ou `meteo_safe_divide`.
- Recalculer `meteo_array_mean` à chaque itération de la boucle de `meteo_array_std_dev`.
- Comparer `den == 0.0` au lieu de `fabs(den) < METEO_EPSILON`.
- Appeler `srand` dans `meteo_fill_random` au lieu d'une seule fois dans `main`.
