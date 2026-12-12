#ifndef CSV_H
#define CSV_H

#include <stdio.h>

#define CSV_LIGNE_MAX   256   //taille max d'une ligne
#define CSV_NB_CHAMPS   9     //nombre de colonnes attendues
#define CSV_ID_MAX      16    //taille max d'un id_vehicule (18)
#define CSV_VIDE        (-1)  //valeur stockée quand un champ optionnel est vide

// Valeurs de la colonne gravite
#define GRAVITE_INDEMNE      1
#define GRAVITE_TUE          2
#define GRAVITE_GRAVE        3
#define GRAVITE_LEGER        4

typedef struct {
    int         annee;                   // année de l'accident (obligatoire)
    int id_collision;            //id de l'accident (obligatoire)
    char          id_vehicule[CSV_ID_MAX]; //id du véhicule ("" si vide)
    int         place;                   // place dans le véhicule
    signed char   type_usager;             // 1 conducteur, 2 passager, 3 piéton
    signed char   gravite;                 // 1 à 4 (obligatoire)
    signed char   genre;                   // 1 masculin, 2 féminin, autre
    int         annee_naissance;         // année de naissance
    signed char   trajet;                  // type de trajet
} Enregistrement;

//Lecteur de fichier
typedef struct {
    FILE         *fichier;
    int num_ligne;
} LecteurCsv;

typedef enum {
    CSV_OK,     //une ligne a été lue et validée
    CSV_FIN,    // fin du fichier
    CSV_ERREUR  // erreur (message déjà affiché)
} StatutCsv;

/* Ouvre le fichier et saute la ligne d'en-tête si elle existe.
 * Retourne 1 si succès, 0 sinon (message d'erreur affiché). */
int csv_ouvrir(LecteurCsv *lecteur, const char *chemin);

// Lit la prochaine ligne non vide et la place dans *enreg
StatutCsv csv_suivant(LecteurCsv *lecteur, Enregistrement *enreg);

//Ferme le fichier
void csv_fermer(LecteurCsv *lecteur);

#endif
