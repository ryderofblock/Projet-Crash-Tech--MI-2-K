#include <stdio.h>
#include "saisie.h"
int saisir_entier(const char *message, int min, int max) {    //demande un nmb entre min et max //
  int nombre;

  while(1){
    printf("%s",message);
    if(scanf("%d",&nombre)==1&&nombre>=min && nombre<=max){   //verification de saisie dans l'intervalle//
        while (getchar() != '\n');
    return nombre;
}
while (getr() != '\n');
        printf("Saisie invalide. Choisis un nombre entre %d et %d.\n", min, max);
    }
}
    
