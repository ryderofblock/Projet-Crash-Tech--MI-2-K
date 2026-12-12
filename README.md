# Projet Crash Tech — MI-2-K

CY Tech — Pré-ING2 — 2026/2027
Auteurs : Aymen Cherif, Yasser Torkani

## Description

Programme en langage C qui analyse les accidents de la route survenus en France entre 2005 et 2024, à partir d'un fichier CSV de l'Observatoire national de la sécurité routière (une ligne par victime).

Le programme propose trois modes. Chacun range les données dans la structure adaptée à la question posée :

| Mode | Ce qu'il permet | Structure utilisée |
|---|---|---|
| `YEAR_DATA` | statistiques d'accidents par année | tableau statique de 20 cases (une par année) |
| `AGE_DATA` | répartition des victimes selon leur âge | liste chaînée (un maillon par âge) |
| `CRASH_DATA` | recherche d'un accident précis | arbre AVL d'accidents, avec une liste de véhicules par accident et une liste de victimes par véhicule |
| `PLACE_DU_MORT` (bonus) | part des personnes tuées qui étaient à la place du passager avant | simples compteurs |

## Compilation

Prérequis : `gcc` et `make`.

```bash
make          # compile le programme et crée l'exécutable crashTech
make clean    # supprime les fichiers .o et l'exécutable
```

Le projet compile avec `-Wall -Wextra -std=c99`, sans avertissement.

## Utilisation

```bash
./crashTech <MODE> <fichier.csv>
```

- `MODE` : `YEAR_DATA`, `AGE_DATA`, `CRASH_DATA` ou `PLACE_DU_MORT`
- `fichier.csv` : le fichier de données (par exemple `data.csv`)

Exemples :

```bash
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
./crashTech PLACE_DU_MORT data.csv
```

Les modes `YEAR_DATA`, `AGE_DATA` et `CRASH_DATA` ouvrent un menu. On choisit une option en tapant son numéro, et `0` permet de quitter. On peut faire autant de consultations que l'on veut avant de quitter.

### Mode `YEAR_DATA` : statistiques par année

Le fichier est lu une seule fois, puis le menu demande une année entre 2005 et 2024. Le programme affiche le nombre d'accidents distincts, le nombre de victimes et leur répartition par gravité.

```text
=== Mode YEAR_DATA ===
1. Afficher les donnees d'une annee
0. Quitter
Choix : 1
Annee (2005-2024) : 2005

--- Statistiques de l'annee 2005 ---
Accidents      : 2
Victimes       : 4
  Indemnes       : 1
  Tues           : 1
  Blesses graves : 1
  Blesses legers : 1
```

### Mode `AGE_DATA` : statistiques par âge

L'âge d'une victime est calculé ainsi : année de l'accident − année de naissance.

| Option | Ce qu'elle affiche |
|---|---|
| 1. Afficher un âge exact | pour un âge (0 à 120 ans) : le nombre de conducteurs, passagers et piétons, et le nombre d'hommes et de femmes |
| 2. Filtrer par tranche d'âge | les mêmes informations, cumulées entre un âge minimum et un âge maximum |
| 3. Afficher tous les âges | une ligne par âge présent dans le fichier |
| 4. Afficher la pyramide des âges | une pyramide dans le terminal, par tranches de 10 ans (0 à 99 ans), avec le pourcentage de chaque tranche |
| 5. Grandes tranches d'âge | le nombre de victimes par catégorie : 0-17, 18-24, 25-64 et 65 ans et plus |
| 6. Pyramide en pourcentages (avec filtres) | la répartition par âge ou par tranche de 10 ans, en pourcentages, en filtrant par type d'usager (conducteur, passager, piéton) et/ou par genre (homme, femme) |

```text
--- Tous les ages ---
Age  25 | Total:    1 | Cond:   1 | Pass:   0 | Piet:   0 | H:   1 | F:   0
Age  28 | Total:    1 | Cond:   0 | Pass:   1 | Piet:   0 | H:   0 | F:   1
```

### Mode `CRASH_DATA` : recherche d'un accident

Tous les accidents sont chargés dans un arbre AVL. L'utilisateur donne une année et un identifiant d'accident (`collision_id`). Le programme affiche les véhicules impliqués avec leur type de trajet, puis, pour chaque véhicule, ses victimes avec leur âge, leur genre et la gravité de leurs blessures.

```text
=== Mode CRASH_DATA ===
1. Rechercher un accident
0. Quitter
Choix : 1
Annee (2005-2024) : 2005
Id de l'accident : 1

--- Accident 00000001 (2005) ---
  Vehicule A01 - trajet : Domicile - travail
     - Conducteur, 25 ans, homme : Indemne
  Vehicule B01 - trajet : Loisirs
     - Conducteur, 30 ans, femme : Blesse grave
     - Passager, 28 ans, femme : Blesse leger
```

Si aucun accident ne correspond, le programme affiche « Aucun accident ne correspond a cette recherche. ».

### Mode `PLACE_DU_MORT` (bonus) : la place du passager avant

Ce mode n'a pas de menu. Il parcourt le fichier, ne garde que les personnes tuées (`severity = 2`) et affiche leur répartition selon leur place (`location`), puis le pourcentage de celles qui étaient à la place du passager avant (`location = 2`).

```text
=== Mode PLACE_DU_MORT ===
Personnes tuees : 5
  Conducteur     :       1  ( 20.0 %)
  Passager avant :       2  ( 40.0 %)
  Pieton         :       1  ( 20.0 %)
  Autre place    :       1  ( 20.0 %)

40.0 % des personnes tuees etaient a la place du passager avant.
```

## Format du fichier de données

Fichier texte avec 9 colonnes séparées par des points-virgules. Une ligne d'en-tête facultative est ignorée.

```text
year;collision_id;vehicule_id;location;user_type;severity;gender;birth_year;purpose
2005;00000001;A01;1;1;1;1;1980;1
```

| Colonne | Signification | Valeurs |
|---|---|---|
| `year` | année de l'accident | 2005 à 2024 |
| `collision_id` | identifiant de l'accident | entier |
| `vehicule_id` | identifiant du véhicule | texte |
| `location` | place de la victime | 1 conducteur, 2 passager avant, 10 piéton, autre |
| `user_type` | type d'usager | 1 conducteur, 2 passager, 3 piéton |
| `severity` | gravité | 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger |
| `gender` | genre | 1 masculin, 2 féminin, autre si non relevé |
| `birth_year` | année de naissance | peut être vide |
| `purpose` | type de trajet | -1/0 non renseigné, 1 domicile-travail, 2 domicile-école, 3 courses, 4 déplacement professionnel, 5 loisirs, 6 et plus autre |

Le programme fonctionne avec n'importe quel fichier qui respecte ce format.

## Gestion des erreurs

Le programme s'arrête avec un message explicite dans les cas suivants :

- nombre d'arguments incorrect, ou mode inconnu ;
- fichier introuvable ou illisible ;
- ligne mal formée : nombre de colonnes différent de 9, valeur non numérique, gravité hors de 1 à 4, année hors de 2005 à 2024, ligne trop longue. Le numéro de la ligne fautive est indiqué ;
- fichier sans aucune donnée ;
- mémoire insuffisante.

Dans les menus, une saisie invalide (lettres, nombre hors limites) est refusée et redemandée. Les lignes vides et les fins de ligne Windows (`\r\n`) sont acceptées. Toute la mémoire allouée est libérée avant de quitter (vérifié avec `valgrind`).

## Organisation du code

```text
Projet-Crash-Tech--MI-2-K/
├── Makefile          # compilation (make, make clean)
├── main.c            # vérification des arguments et choix du mode
├── saisie.c / .h     # saisie sécurisée d'un entier dans les menus
├── csv.c / .h        # lecture et validation du fichier CSV, ligne par ligne
├── annee.h           # structure StatsAnnee et constantes du mode YEAR_DATA
├── annee_charge.c    # remplissage du tableau des 20 années
├── annee.c           # menu et affichage du mode YEAR_DATA
├── age.c / .h        # liste chaînée des âges, filtres, pyramide et menu AGE_DATA
├── crash.h           # structures Accident, Vehicule, Victime et prototypes
├── avl.c             # arbre AVL : insertion, rotations, recherche, libération
├── crash.c           # chargement des accidents, affichage et menu CRASH_DATA
├── place.c / .h      # bonus PLACE_DU_MORT
└── README.md
```

Tous les modes lisent le fichier avec le même module `csv.c` (csv_ouvrir, csv_suivant, csv_fermer).

## Limitations

- Le comptage des accidents du mode `YEAR_DATA` suppose que les victimes d'un même accident sont sur des lignes consécutives, comme dans le fichier fourni.
- En mode `AGE_DATA`, les victimes dont l'année de naissance n'est pas renseignée, ou dont l'âge calculé est hors de 0 à 120 ans, ne sont pas comptées.
- Si l'entrée standard est fermée (Ctrl+D) pendant un menu, le programme affiche un message et s'arrête immédiatement, sans libérer les structures déjà chargées.
- Le mode `CRASH_DATA` charge tout le fichier en mémoire au démarrage, ce qui prend environ une seconde sur un fichier de la taille du jeu de données complet.

## Bonus réalisés

- Mode `PLACE_DU_MORT` : pourcentage des personnes tuées qui étaient à la place du passager avant.
- Pyramide des âges dans le terminal, par tranches de 10 ans.
- Regroupement par grandes catégories d'âge (0-17, 18-24, 25-64, 65+).
- Filtrage du mode `AGE_DATA` par tranche d'âge.
