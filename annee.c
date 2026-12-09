#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saisie.h"
#include "annee.h"

#define TAILLE_LIGNE 512
#define TAILLE_ID 64
#define MAX_ACCIDENTS 10000

static int deja_compte(char ids[][TAILLE_ID], int nb_ids, const char *id) {              // on verifie si l'idf d'accident a deja un compte 
    for (int i = 0; i < nb_ids; i++) {
        if (strcmp(ids[i], id) == 0) {
            return 1;
        }
    }
    return 0;
}

static void afficher_annee(const char *fichier_csv, int annee_cible) {
    FILE *f = fopen(fichier_csv, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir %s\n", fichier_csv);
        return;
    }

    char ligne[TAILLE_LIGNE];
    char ids_vus[MAX_ACCIDENTS][TAILLE_ID];
    int nb_accidents = 0;
    int nb_victimes = 0;
    int indemnes = 0;
    int tues = 0;
    int blesses_graves = 0;
    int blesses_legers = 0;
    int premiere_ligne = 1;

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (premiere_ligne) {
            premiere_ligne = 0;
            continue;
        }


        char copie[TAILLE_LIGNE];              // on doit copier car strtok coupe direcetement la chaine
        strcpy(copie, ligne);

        char *col1 = strtok(copie, ";,");
        if (col1 == NULL || atoi(col1) != annee_cible) {
            continue;
        }

        // verification du meme accidant 
        char *col2 = strtok(NULL, ";,");
        if (col2 != NULL && nb_accidents < MAX_ACCIDENTS) {
            col2[strcspn(col2, "\r\n")] = '\0';
            if (!deja_compte(ids_vus, nb_accidents, col2)) {
                strcpy(ids_vus[nb_accidents], col2);
                nb_accidents++;
            }
        }

     // gravite de la victime 
        char *col7 = NULL;
        for (int i = 3; i <= 7; i++) {
            col7 = strtok(NULL, ";,");
            if (col7 == NULL) {
                break;
            }
        }

        if (col7 != NULL) {
            nb_victimes++;
            int gravite = atoi(col7);
            if (gravite == 1) {
                indemnes++;
            } else if (gravite == 2) {
                tues++;
            } else if (gravite == 3) {
                blesses_graves++;
            } else if (gravite == 4) {
                blesses_legers++;
            }
        }
    }

    printf("\n--- Statistiques de l'annee %d ---\n", annee_cible);
    printf("Accidents      : %d\n", nb_accidents);
    printf("Victimes       : %d\n", nb_victimes);
    printf("  Indemnes       : %d\n", indemnes);
    printf("  Tues           : %d\n", tues);
    printf("  Blesses graves : %d\n", blesses_graves);
    printf("  Blesses legers : %d\n", blesses_legers);

    fclose(f);
}

/* Menu principal du mode YEAR_DATA */
void menu_annee(const char *fichier_csv) {
    int choix;
    int annee;

    while (1) {
        printf("\n=== Mode YEAR_DATA ===\n");
        printf("1. Afficher les donnees d'une annee\n");
        printf("0. Quitter\n");

        choix = saisir_entier("Choix : ", 0, 1);
        if (choix == 0) {
            printf("Sortie du mode YEAR_DATA.\n");
            break;
        }

        annee = saisir_entier("Annee (2005-2024) : ", 2005, 2024);
        afficher_annee(fichier_csv, annee);
    }
}
