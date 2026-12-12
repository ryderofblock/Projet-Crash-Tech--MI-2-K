#include <stdio.h>
#include "saisie.h"
#include "annee.h"

// affiche les statistiques d'une annee a partir du tableau rempli par charger_annees
static void afficher_annee(const StatsAnnee stats[NB_ANNEES], int annee) {
    const StatsAnnee *s = &stats[annee - ANNEE_MIN];
    unsigned int total = s->nb_victimes[0] + s->nb_victimes[1] + s->nb_victimes[2] + s->nb_victimes[3];

    printf("\n--- Statistiques de l'annee %d ---\n", annee);
    if (s->nb_accidents == 0) {
        printf("Aucun accident enregistre pour cette annee.\n");
        return;
    }
    printf("Accidents      : %u\n", s->nb_accidents);
    printf("Victimes       : %u\n", total);
    printf("  Indemnes       : %u\n", s->nb_victimes[0]);
    printf("  Tues           : %u\n", s->nb_victimes[1]);
    printf("  Blesses graves : %u\n", s->nb_victimes[2]);
    printf("  Blesses legers : %u\n", s->nb_victimes[3]);
}

/* Menu principal du mode YEAR_DATA */
void menu_annee(const char *fichier_csv) {
    StatsAnnee stats[NB_ANNEES];   // tableau statique : une case par annee
    int choix;
    int annee;

    // on lit le fichier une seule fois au debut
    if (!charger_annees(fichier_csv, stats)) {
        return;
    }

    while (1) {
        printf("\n=== Mode YEAR_DATA ===\n");
        printf("1. Afficher les donnees d'une annee\n");
        printf("0. Quitter\n");

        choix = saisir_entier("Choix : ", 0, 1);
        if (choix == 0) {
            printf("Sortie du mode YEAR_DATA.\n");
            break;
        }

        annee = saisir_entier("Annee (2005-2024) : ", ANNEE_MIN, ANNEE_MAX);
        afficher_annee(stats, annee);
    }
}
