#include <stdio.h>
#include <stdlib.h>
#include "saisie.h"

// vide le reste de la ligne tapee ; renvoie EOF si l'entree est fermee (Ctrl+D / Ctrl+Z)
static int vider_ligne(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return c;
}

int saisir_entier(const char *message, int min, int max) {  //demande un nbm (entier) entre min et max et nettoie en cas d'erreur
    int nombre;

    while (1) {
        printf("%s", message);

        int lu = scanf("%d", &nombre);
        if (lu == EOF) { // plus rien a lire : on arrete au lieu de boucler a l'infini
            fprintf(stderr, "\nErreur : fin de saisie, arret du programme.\n");
            exit(EXIT_FAILURE);
        }

        if (lu == 1 && nombre >= min && nombre <= max) { //Si le nombre est valide, on vide la touche Entree avant de le renvoyer
            vider_ligne();
            return nombre;
        }
        if (vider_ligne() == EOF) {
            fprintf(stderr, "\nErreur : fin de saisie, arret du programme.\n");
            exit(EXIT_FAILURE);
        }
        printf("Saisie invalide. Choisis un nombre entre %d et %d.\n", min, max); 
    }
}
