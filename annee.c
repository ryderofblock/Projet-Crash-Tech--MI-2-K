#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saisie.h"
#include "annee.h"

#define TAILLE_LIGNE 512

static void afficher_annee(const char *fichier_csv, int annee_cible) { //static : visible uniquement dans annee.c 
    FILE *f = fopen(fichier_csv, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir %s\n", fichier_csv);
        return;
    }

    char ligne[TAILLE_LIGNE];
    int nb_trouves = 0;
    int premiere_ligne = 1;

    printf("\n--- Resultats pour l'annee %d ---\n", annee_cible);

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (premiere_ligne) {
            premiere_ligne = 0;
            continue;
        }

        char copie[TAILLE_LIGNE];
        strcpy(copie, ligne);

        char *champ = strtok(copie, ";,");
        if (champ != NULL && atoi(champ) == annee_cible) {
            ligne[strcspn(ligne, "\r\n")] = '\0'; // enleve le retour a la ligne 
            puts(ligne);
            nb_trouves++;
        }
    }

    if (nb_trouves > 0) {
        printf("Total : %d ligne(s)\n", nb_trouves);
    } else {
        printf("Rien trouve pour %d.\n", annee_cible);
    }

    fclose(f);
}

/* Menu du mode YEAR_DATA */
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

        annee = saisir_entier("Annee : ", 1900, 2026);
        afficher_annee(fichier_csv, annee);
    }
}
