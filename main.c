#include <stdio.h>
#include <string.h>
#include "saisie.h"
#include "annee.h"
#include "age.h"
#include "csv.h"
#include "place.h"

// a changer si Aymen a appele sa fonction autrement
void menu_crash(const char *fichier_csv);

int main(int argc, char *argv[]) {
    // il faut le mode et le chemin du csv
    if (argc != 3) {
        printf("Utilisation : %s <YEAR_DATA|AGE_DATA|CRASH_DATA|PLACE_DU_MORT> <fichier.csv>\n", argv[0]);
        return 1;
    }

    const char *mode = argv[1];
    const char *fichier_csv = argv[2];

    // on teste juste que le fichier s'ouvre bien avant de lancer un menu
    FILE *f = fopen(fichier_csv, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir %s\n", fichier_csv);
        return 1;
    }
    fclose(f);

    // on envoie vers le bon mode
    if (strcmp(mode, "YEAR_DATA") == 0) {
        menu_annee(fichier_csv);
    } else if (strcmp(mode, "AGE_DATA") == 0) {
        menu_age(fichier_csv);
    } else if (strcmp(mode, "CRASH_DATA") == 0) {
        menu_crash(fichier_csv);
    }else if (strcmp(mode, "PLACE_DU_MORT") == 0) {
        mode_place_du_mort(fichier_csv); 
    }else {
        printf("Mode inconnu : %s\n", mode);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA,PLACE_DU_MORT\n");
        return 1;
    }

    return 0;
}
