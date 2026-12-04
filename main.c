#include <stdio.h>
#include <string.h>
#include "saisie.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {               //max 2 arguments 
        printf("Utilisation : %s <MODE> <fichier.csv>\n", argv[0]);
        return 1;
    }

    const char *mode = argv[1]; // recup du mode demandé
    const char *fichier_csv = //argv[2]; 
   
    
    FILE *f = fopen(fichier_csv, "r");
    if (f == NULL) {                                                //verif que le fichier existe et peut etre ouvert
        printf("Erreur : impossible d'ouvrir le fichier %s\n", fichier_csv);
        return 1;
    }
    fclose(f);

    if (strcmp(mode, "YEAR_DATA") == 0) {
         printf("Mode YEAR_DATA selectionne.\n");
    }
    else if (strcmp(mode, "AGE_DATA") == 0) {
        printf("Mode AGE_DATA selectionne.\n");
    }
    else if (strcmp(mode, "CRASH_DATA") == 0) {
        printf("Mode CRASH_DATA selectionne.\n");
    } 
    else {
    printf("Mode inconnu : %s\n", mode);
    return 1;

    }
    return 0;
    }
  
