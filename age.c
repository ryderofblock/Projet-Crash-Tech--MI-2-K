#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saisie.h"
#include "age.h"

#define TAILLE_LIGNE 512

//fonction creation maillon pour un age 
static NoeudAge *creer_maillon(int age) {
    NoeudAge *n = malloc(sizeof(NoeudAge));
    if (n == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
        return NULL;
    }

    n->age = age;
    n->nb_conducteurs = 0;
    n->nb_passagers = 0;
    n->nb_pietons = 0;
    n->nb_hommes = 0;
    n->nb_femmes = 0;
    n->suivant = NULL;
    return n;
}

// fonction de Cherche un age dans la liste, ou cree le maillon s'il n'existe pas encore 
static NoeudAge *trouver_ou_creer(NoeudAge **tete, int age) {
    NoeudAge *actuel = *tete;
    while (actuel != NULL) {
        if (actuel->age == age) {
            return actuel;
        }
        actuel = actuel->suivant;
    }

    NoeudAge *nouveau = creer_maillon(age);
    if (nouveau == NULL) {
        return NULL;
    }

    nouveau->suivant = *tete;
    *tete = nouveau;
    return nouveau;
}

//ajoute une pers selon sexe et type
static void compter_usager(NoeudAge *n, int type_usager, int sexe) {
    if (n == NULL) {
        return;
    }

    if (type_usager == 1) {
        n->nb_conducteurs++;
    } else if (type_usager == 2) {
        n->nb_passagers++;
    } else if (type_usager == 3) {
        n->nb_pietons++;
    }

    if (sexe == 1) {
        n->nb_hommes++;
    } else if (sexe == 2) {
        n->nb_femmes++;
    }
}

//charge le csv dans la liste chainee 
static NoeudAge *charger_ages(const char *fichier_csv) {
    FILE *f = fopen(fichier_csv, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir %s\n", fichier_csv);
        return NULL;
    }

    NoeudAge *tete = NULL;
    char ligne[TAILLE_LIGNE];
    int premiere_ligne = 1;

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (premiere_ligne) {
            premiere_ligne = 0;
            continue;
        }

        char copie[TAILLE_LIGNE];
        strcpy(copie, ligne);

        //lecture colone utiles 
        char *c_annee = strtok(copie, ";,");
        strtok(NULL, ";,");
        strtok(NULL, ";,");
        char *c_type = strtok(NULL, ";,");
        char *c_sexe = strtok(NULL, ";,");
        char *c_age  = strtok(NULL, ";,");

        if (c_annee == NULL || c_type == NULL || c_sexe == NULL || c_age == NULL) {
            continue;
        }

        int annee = atoi(c_annee);
        int type_usager = atoi(c_type);
        int sexe = atoi(c_sexe);
        int val = atoi(c_age);

        /* Si la colonne contient une annee de naissance, on calcule l'age */
        int age = (val > 1800 && annee >= val) ? (annee - val) : val;
        if (age < 0 || age > 120) {
            continue;
        }

        NoeudAge *n = trouver_ou_creer(&tete, age);
        compter_usager(n, type_usager, sexe);
    }

    fclose(f);
    return tete;
}


static void afficher_maillon(const NoeudAge *n) {
    int total = n->nb_conducteurs + n->nb_passagers + n->nb_pietons;
    printf("Age %3d | Total: %4d | Cond: %3d | Pass: %3d | Piet: %3d | H: %3d | F: %3d\n",
           n->age, total, n->nb_conducteurs, n->nb_passagers, n->nb_pietons,
           n->nb_hommes, n->nb_femmes);
}


static void afficher_age_exact(const NoeudAge *tete, int age_cible) {
    const NoeudAge *actuel = tete;
    while (actuel != NULL) {
        if (actuel->age == age_cible) {
            printf("\n--- Age %d ---\n", age_cible);
            afficher_maillon(actuel);
            return;
        }
        actuel = actuel->suivant;
    }
    printf("\nAucune donnee pour l'age %d.\n", age_cible);
}


static void afficher_tranche(const NoeudAge *tete, int min_age, int max_age) {
    const NoeudAge *actuel = tete;
    int cond = 0, pass = 0, piet = 0, h = 0, f = 0, total_lignes = 0;

    while (actuel != NULL) {
        if (actuel->age >= min_age && actuel->age <= max_age) {
            cond += actuel->nb_conducteurs;
            pass += actuel->nb_passagers;
            piet += actuel->nb_pietons;
            h += actuel->nb_hommes;
            f += actuel->nb_femmes;
            total_lignes++;
        }
        actuel = actuel->suivant;
    }

    printf("\n--- Tranche %d - %d ans ---\n", min_age, max_age);
    if (total_lignes == 0) {
        printf("Aucune donnee dans cette tranche.\n");
        return;
    }

    printf("Total usagers : %d\n", cond + pass + piet);
    printf("  Conducteurs : %d\n", cond);
    printf("  Passagers   : %d\n", pass);
    printf("  Pietons     : %d\n", piet);
    printf("  Hommes      : %d\n", h);
    printf("  Femmes      : %d\n", f);
}

/* Affiche tous les ages de la liste */
static void afficher_tout(const NoeudAge *tete) {
    const NoeudAge *actuel = tete;
    printf("\n--- Tous les ages ---\n");
    while (actuel != NULL) {
        afficher_maillon(actuel);
        actuel = actuel->suivant;
    }
}

void age_free(NoeudAge *tete) {
    NoeudAge *actuel = tete;
    while (actuel != NULL) {
        NoeudAge *suivant = actuel->suivant;
        free(actuel);
        actuel = suivant;
    }
}

/* Menu du mode AGE_DATA */
void menu_age(const char *fichier_csv) {
    NoeudAge *liste = charger_ages(fichier_csv);
    if (liste == NULL) {
        return;
    }

    int choix;
    while (1) {
        printf("\n=== Mode AGE_DATA ===\n");
        printf("1. Afficher un age exact\n");
        printf("2. Filtrer par tranche d'age\n");
        printf("3. Afficher tous les ages\n");
        printf("0. Quitter\n");

        choix = saisir_entier("Choix : ", 0, 3);
        if (choix == 0) {
            printf("Sortie du mode AGE_DATA.\n");
            break;
        }

        if (choix == 1) {
            int age = saisir_entier("Age (0-120) : ", 0, 120);
            afficher_age_exact(liste, age);
        } else if (choix == 2) {
            int min_age = saisir_entier("Age minimum (0-120) : ", 0, 120);
            int max_age = saisir_entier("Age maximum (0-120) : ", min_age, 120);
            afficher_tranche(liste, min_age, max_age);
        } else if (choix == 3) {
            afficher_tout(liste);
        }
    }

    age_free(liste);
}
