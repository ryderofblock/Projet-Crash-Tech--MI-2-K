#ifndef CSV_H
#define CSV_H

#include <stdio.h>

#define CSV_LINE_MAX    256   //taille max d'une ligne 
#define CSV_FIELD_COUNT 9     //nombre de colonnes attendues
#define CSV_ID_MAX      16    //taille max d'un vehicle_id (18)          
#define CSV_EMPTY       (-1)  //valeur stockée quand un champ optionnel est vide 

// Valeurs de la colonne severity 
#define SEVERITY_UNHARMED      1
#define SEVERITY_KILLED        2
#define SEVERITY_SERIOUS       3
#define SEVERITY_LIGHT         4

typedef struct {
    int         year;                    // année de l'accident (obligatoire) 
    int collision_id;            //id de l'accident (obligatoire)     
    char          vehicle_id[CSV_ID_MAX];  //id du véhicule ("" si vide)        
    int         location;                // place dans le véhicule            
    signed char   user_type;               // 1 conducteur, 2 passager, 3 piéton 
    signed char   severity;                // 1 à 4 (obligatoire)                
    signed char   gender;                  // 1 masculin, 2 féminin, autre       
    int         birth_year;              // année de naissance                 
    signed char   purpose;                 // type de trajet                     
} Record;

//Lecteur de fichier 
typedef struct {
    FILE         *file;
    int line;
} CsvReader;

typedef enum {
    CSV_OK,     //une ligne a été lue et validée 
    CSV_END,    // fin du fichier                 
    CSV_ERROR   // erreur (message déjà affiché)  
} CsvStatus;

/* Ouvre le fichier et saute la ligne d'en-tête si elle existe.
 * Retourne 1 si succès, 0 sinon (message d'erreur affiché). */
int csv_open(CsvReader *reader, const char *path);

// Lit la prochaine ligne non vide et la place dans *record
CsvStatus csv_next(CsvReader *reader, Record *record);

//Ferme le fichier
void csv_close(CsvReader *reader);

#endif
