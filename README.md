# Projet-Crash-Tech--MI-2-K
CY Tech — Pré-ING2, MI-2-K — 2026/2027
## Description
Programme en langage C d'analyse de données d'accidents de la route entre 2005 et 2024. Il permet de consulter les statistiques par année, d'analyser la répartition des usagers selon leur âge et de rechercher des accidents. Les données sont chargées depuis un fichier CSV et traitées avec différentes structures de données : tableaux, listes chaînées et arbres AVL.
## Fonctionnalités
Analyse par année (`YEAR_DATA`)
- Consultation des statistiques d'une année (2005–2024)
- Comptage des accidents distincts et du total des victimes
- Répartition des victimes par niveau de gravité
- Recherche de la meilleure et de la pire année
Analyse par âge (`AGE_DATA`)
- Affichage des statistiques pour un âge précis
- Filtrage par tranche d'âge
- Affichage de tous les âges recensés (répartition par type d'usager et par sexe)
- Pyramide des âges dans le terminal (tranches de 10 ans)
- Regroupement par grandes catégories d'âge (0-17, 18-24, 25-64, 65+)

Analyse des accidents (`CRASH_DATA`)
- Stockage et équilibrage des accidents dans un arbre AVL
- Recherche d'un accident et regroupement des informations associées
## Règles et codes

Gravité des usagers :
- `1` : Indemne
- `2` : Tué
- `3` : Blessé grave
- `4` : Blessé léger

Types d'usagers :
- `1` : Conducteur
- `2` : Passager
- `3` : Piéton

## Structure du projet
Projet-Crash-Tech--MI-2-K/
 ```text
├── main.c            # Point d'entrée et sélection du mode
├── saisie.c          # Lecture et validation des saisies utilisateur
├── saisie.h
├── annee.c           # Menus et affichage des statistiques annuelles
├── annee.h
├── annee_charge.c    # Chargement des données annuelles
├── age.c             # Liste chaînée, filtres, pyramide et grandes tranches
├── age.h
├── csv.c             # Lecture et validation des fichiers CSV
├── csv.h
├── avl.c             # Arbre AVL pour le mode CRASH_DATA
├── Makefile          # Compilation du projet
└── README.md
