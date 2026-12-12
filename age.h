#ifndef AGE_H
#define AGE_H

typedef struct NoeudAge {
    int age;
    int nb_conducteurs;
    int nb_passagers;
    int nb_pietons;
    int nb_hommes;
    int nb_femmes;
    // nb_croise[type][genre] : type 1 conducteur, 2 passager, 3 pieton (0 autre)
    //                          genre 1 homme, 2 femme (0 autre)
    int nb_croise[4][3];
    struct NoeudAge *suivant;
} NoeudAge;

void menu_age(const char *fichier_csv);
void age_liberer(NoeudAge *tete);

#endif

