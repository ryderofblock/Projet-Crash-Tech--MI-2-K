#ifndef AGE_H
#define AGE_H

typedef struct NoeudAge {
    int age;
    int nb_conducteurs;
    int nb_passagers;
    int nb_pietons;
    int nb_hommes;
    int nb_femmes;
    struct NoeudAge *suivant;
} NoeudAge;

void menu_age(const char *fichier_csv);
void age_liberer(NoeudAge *tete);

#endif

