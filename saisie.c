#include <stdio.h>
#include "saisie.h"

int saisir_entier(const char *message, int min, int max) {  //demande un nbm (entier) entre min et max et nettoie en cas d'erreur//
    int nombre;

    while (1) {
        printf("%s", message);

    
        if (scanf("%d", &nombre) == 1 && nombre >= min && nombre <= max) { //Si le nombre est valide, on vide la touche Entree avant de le renvoyer//
            while (getchar() != '\n');
            return nombre;
        }
        while (getchar() != '\n');
        printf("Saisie invalide. Choisis un nombre entre %d et %d.\n", min, max); 
    }
}
