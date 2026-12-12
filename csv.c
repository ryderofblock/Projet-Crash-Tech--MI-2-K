#include<stdio.h>
#include<stdlib.h>
#include "csv.h"
#include <ctype.h>    // pour isdigit
#include <errno.h>    // pour errno (utilisé par strerror et strtol)
#include <string.h>

// Lecture du fichier CSV ligne par ligne.
// En gros on fait : csv_ouvrir -> csv_suivant en boucle -> csv_fermer


// Ouvre le fichier et saute la ligne d'en-tête s'il y en a une
int csv_ouvrir(LecteurCsv *lecteur, const char *chemin){
    int c;
    lecteur->num_ligne = 0;
    lecteur->fichier = fopen(chemin, "r");
    if(lecteur->fichier == NULL){
        // strerror(errno) donne la vraie raison (fichier introuvable, pas les droits...)
        fprintf(stderr, "Erreur: impossible d'ouvrir %s : %s\n", chemin, strerror(errno));
        return 0;
    }

    // On regarde le tout premier caractère pour savoir s'il y a un en-tête
    c = fgetc(lecteur->fichier);
    if(c == EOF){
        return 1; // fichier vide, pas une erreur, csv_suivant renverra juste CSV_FIN
    }
    if(isdigit(c)){
        // Ça commence par un chiffre donc c'est déjà une année -> pas d'en-tête.
        // On remet le caractère dans le fichier sinon on perdrait le début de la ligne
        ungetc(c, lecteur->fichier);
    } else {
        // Sinon c'est l'en-tête (year;collision_id;...), on lit jusqu'au \n pour le sauter
        while(c != '\n' && c != EOF){
            c = fgetc(lecteur->fichier);
        }
        lecteur->num_ligne = 1; // l'en-tête compte comme ligne 1, pour avoir les bons numéros dans les erreurs
    }
    return 1;
}

void csv_fermer(LecteurCsv *lecteur){
    if(lecteur->fichier!=NULL){
        fclose(lecteur->fichier);
        lecteur->fichier=NULL; // comme ça si on appelle csv_fermer 2 fois ça plante pas
    }
}

// Coupe la ligne à chaque ';' ou ',' et range un pointeur vers chaque morceau dans champs[].
// On n'utilise pas strtok exprès : strtok saute les champs vides ("2022;;5" donnerait
// 2 champs au lieu de 3) et toutes les colonnes seraient décalées.
// Renvoie le nombre de champs trouvés, ou max+1 s'il y en a trop.
static int separer_champs(char *ligne, char *champs[], int max){
    int n = 0;
    char *p = ligne;

    champs[n++] = p; // le premier champ commence au début de la ligne
    while(*p != '\0'){
        if(*p == ',' || *p == ';'){
            *p = '\0'; // on remplace le séparateur par \0 -> le champ d'avant devient une chaîne à part
            if(n >= max){
                return max + 1; // trop de colonnes, pas la peine de continuer
            }
            champs[n++] = p + 1; // le champ suivant commence juste après
        }
        p++;
    }
    return n;
}

// Transforme le texte d'un champ en nombre.
// - champ vide + obligatoire -> erreur
// - champ vide + optionnel   -> on met CSV_VIDE (-1)
// Renvoie 1 si c'est bon, 0 si le champ est pas valide.
static int lire_entier(const char *texte, int obligatoire, long *valeur){
    char *fin;

    if(texte[0] == '\0'){
        if(obligatoire){
            return 0;
        }
        *valeur = CSV_VIDE;
        return 1;
    }
    // strtol plutôt que atoi : atoi renvoie 0 pour "abc" et on ne verrait pas l'erreur.
    // fin pointe sur le premier caractère que strtol n'a pas pu lire.
    errno = 0;
    *valeur = strtol(texte, &fin, 10);
    // fin == texte    -> aucun chiffre lu ("abc")
    // *fin != '\0'    -> il reste des trucs après le nombre ("12x")
    // errno != 0      -> nombre trop grand
    if(errno != 0 || fin == texte || *fin != '\0'){
        return 0;
    }
    return 1;
}

// Petite fonction pour pas réécrire le même fprintf partout dans csv_suivant
static StatutCsv erreur(const LecteurCsv *lecteur, const char *message){
    fprintf(stderr, "Erreur ligne %d : %s\n", lecteur->num_ligne, message);
    return CSV_ERREUR;
}

// Lit la ligne suivante du fichier et remplit *enreg.
// Renvoie CSV_OK si la ligne est bonne, CSV_ERREUR si elle a un problème
// (on peut rappeler csv_suivant derrière pour passer à la suivante), CSV_FIN à la fin.
StatutCsv csv_suivant(LecteurCsv *lecteur, Enregistrement *enreg){
    char ligne[CSV_LIGNE_MAX];
    char *champs[CSV_NB_CHAMPS];
    int nb_champs;
    long valeur;      // long parce que strtol renvoie un long, on caste après
    size_t longueur;
    int c;

    // On boucle seulement pour sauter les lignes vides, sinon on sort par un return
    while(fgets(ligne, sizeof(ligne), lecteur->fichier) != NULL){
        lecteur->num_ligne++;

        // fgets garde le \n à la fin, on l'enlève
        longueur = strlen(ligne);
        if(longueur > 0 && ligne[longueur-1] == '\n'){
            ligne[--longueur] = '\0';
        } else if(!feof(lecteur->fichier)){
            // Pas de \n et pas la fin du fichier -> la ligne était plus grande que le tableau.
            // On lit le reste pour que le prochain appel reparte bien sur une nouvelle ligne
            do{
                c = fgetc(lecteur->fichier);
            } while(c != '\n' && c != EOF);
            return erreur(lecteur, "ligne trop longue");
        }
        // Les fichiers faits sous Windows finissent par \r\n, on enlève aussi le \r
        if(longueur > 0 && ligne[longueur-1] == '\r'){
            ligne[--longueur] = '\0';
        }

        // Ligne vide -> on l'ignore et on passe à la suivante
        if(longueur == 0){
            continue;
        }

        nb_champs = separer_champs(ligne, champs, CSV_NB_CHAMPS);
        if(nb_champs != CSV_NB_CHAMPS){
            return erreur(lecteur, "nombre de colonnes incorrect");
        }

        // Maintenant on remplit l'enregistrement colonne par colonne (même ordre que dans le fichier).
        // Pour lire_entier : 1 = obligatoire, 0 = peut être vide

        // colonne 0 : annee, obligatoire
        if(!lire_entier(champs[0], 1, &valeur)){
            return erreur(lecteur, "annee invalide");
        }
        enreg->annee = (int)valeur;

        // colonne 1 : id_collision, obligatoire
        if(!lire_entier(champs[1], 1, &valeur)){
            return erreur(lecteur, "id_collision invalide");
        }
        enreg->id_collision = (int)valeur;

        // colonne 2 : id_vehicule, c'est du texte donc pas de conversion.
        // On vérifie que ça rentre dans le tableau (>= car il faut la place du \0)
        if(strlen(champs[2]) >= CSV_ID_MAX){
            return erreur(lecteur, "id_vehicule trop long");
        }
        strcpy(enreg->id_vehicule, champs[2]); // si c'est vide on copie juste ""

        // colonne 3 : place, optionnelle
        if(!lire_entier(champs[3], 0, &valeur)){
            return erreur(lecteur, "place invalide");
        }
        enreg->place = (int)valeur;

        // colonne 4 : type_usager, optionnel, mais si y a une valeur elle doit être 1, 2 ou 3
        if(!lire_entier(champs[4], 0, &valeur) ||
           (valeur != CSV_VIDE && (valeur < 1 || valeur > 3))){
            return erreur(lecteur, "type_usager invalide");
        }
        enreg->type_usager = (signed char)valeur;

        // colonne 5 : gravite, obligatoire et entre 1 et 4
        if(!lire_entier(champs[5], 1, &valeur) ||
           valeur < GRAVITE_INDEMNE || valeur > GRAVITE_LEGER){
            return erreur(lecteur, "gravite invalide");
        }
        enreg->gravite = (signed char)valeur;

        // colonne 6 : genre, optionnel.
        // On vérifie juste que ça tient dans un signed char (max 127)
        if(!lire_entier(champs[6], 0, &valeur) || valeur < CSV_VIDE || valeur > 127){
            return erreur(lecteur, "genre invalide");
        }
        enreg->genre = (signed char)valeur;

        // colonne 7 : annee_naissance, optionnelle
        if(!lire_entier(champs[7], 0, &valeur)){
            return erreur(lecteur, "annee_naissance invalide");
        }
        enreg->annee_naissance = (int)valeur;

        // colonne 8 : trajet, optionnel, même vérif que genre
        if(!lire_entier(champs[8], 0, &valeur) || valeur < CSV_VIDE || valeur > 127){
            return erreur(lecteur, "trajet invalide");
        }
        enreg->trajet = (signed char)valeur;

        return CSV_OK; // tout est bon
    }
    // fgets a renvoyé NULL -> plus rien à lire
    return CSV_FIN;
}
