#ifndef CRASH_H
#define CRASH_H

#include "csv.h"

typedef struct Victime {
    short annee_naissance;
    signed char type_usager;
    signed char genre;
    signed char gravite;
    struct Victime *suivant;
} Victime;

typedef struct Vehicule {
    char id[CSV_ID_MAX];
    signed char trajet;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

typedef struct Accident {
    unsigned long long cle;   // annee * 100000000 + id_collision
    short annee;
    int id_collision;
    signed char hauteur;
    Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;
} Accident;

unsigned long long calculer_cle(int annee, int id_collision);
int avl_hauteur(const Accident *noeud);
Accident *avl_inserer(Accident *noeud, int annee, int id_collision, Accident **trouve);
Accident *avl_chercher(Accident *racine, unsigned long long cle);
void avl_liberer(Accident *racine);

void menu_crash(const char *fichier_csv);

#endif
