#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash.h"
#include "saisie.h"

static Vehicule *trouver_ou_ajouter_vehicule(Accident *accident, const Record *ligne) {
    Vehicule *courant = accident->vehicules;
    Vehicule *dernier = NULL;

    while (courant != NULL) {
        if (strcmp(courant->id, ligne->vehicle_id) == 0) {
            return courant;
        }
        dernier = courant;
        courant = courant->suivant;
    }

    Vehicule *nouveau = malloc(sizeof(Vehicule));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante\n");
        exit(EXIT_FAILURE);
    }
    strcpy(nouveau->id, ligne->vehicle_id);
    nouveau->trajet = ligne->purpose;
    nouveau->victimes = NULL;
    nouveau->suivant = NULL;

    // ajout en fin de liste pour garder l'ordre du fichier
    if (dernier == NULL) {
        accident->vehicules = nouveau;
    } else {
        dernier->suivant = nouveau;
    }
    return nouveau;
}

static void ajouter_victime(Vehicule *vehicule, const Record *ligne) {
    Victime *nouvelle = malloc(sizeof(Victime));
    if (nouvelle == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante\n");
        exit(EXIT_FAILURE);
    }
    nouvelle->annee_naissance = (short)ligne->birth_year;
    nouvelle->type_usager = ligne->user_type;
    nouvelle->genre = ligne->gender;
    nouvelle->gravite = ligne->severity;
    nouvelle->suivant = NULL;

    if (vehicule->victimes == NULL) {
        vehicule->victimes = nouvelle;
    } else {
        Victime *courant = vehicule->victimes;
        while (courant->suivant != NULL) {
            courant = courant->suivant;
        }
        courant->suivant = nouvelle;
    }
}

// Renvoie 1 si succès, 0 si erreur. *racine reçoit l'arbre rempli.
static int charger_accidents(const char *fichier_csv, Accident **racine) {
    CsvReader lecteur;
    Record ligne;
    CsvStatus statut;
    Accident *accident = NULL;
    int nb_lignes = 0;

    *racine = NULL;
    if (!csv_open(&lecteur, fichier_csv)) {
        return 0;
    }

    while ((statut = csv_next(&lecteur, &ligne)) == CSV_OK) {
        // les victimes d'un même accident se suivent : pas besoin de rechercher dans l'arbre
        if (accident == NULL || accident->cle != calculer_cle(ligne.year, ligne.collision_id)) {
            *racine = avl_inserer(*racine, ligne.year, ligne.collision_id, &accident);
        }
        Vehicule *vehicule = trouver_ou_ajouter_vehicule(accident, &ligne);
        ajouter_victime(vehicule, &ligne);
        nb_lignes++;
    }

    csv_close(&lecteur);

    if (statut == CSV_ERROR) {
        avl_liberer(*racine);
        *racine = NULL;
        return 0;
    }
    if (nb_lignes == 0) {
        fprintf(stderr, "Erreur : le fichier %s ne contient aucune donnee\n", fichier_csv);
        return 0;
    }
    return 1;
}

static const char *texte_gravite(int gravite) {
    switch (gravite) {
        case 1: return "Indemne";
        case 2: return "Tue";
        case 3: return "Blesse grave";
        case 4: return "Blesse leger";
        default: return "Inconnue";
    }
}

static const char *texte_usager(int type) {
    switch (type) {
        case 1: return "Conducteur";
        case 2: return "Passager";
        case 3: return "Pieton";
        default: return "Usager inconnu";
    }
}

static const char *texte_genre(int genre) {
    switch (genre) {
        case 1: return "homme";
        case 2: return "femme";
        default: return "genre non renseigne";
    }
}

static const char *texte_trajet(int trajet) {
    switch (trajet) {
        case 1: return "Domicile - travail";
        case 2: return "Domicile - ecole";
        case 3: return "Courses";
        case 4: return "Deplacement professionnel";
        case 5: return "Loisirs";
        default: return (trajet >= 6) ? "Autre" : "Non renseigne";
    }
}

static void afficher_accident(const Accident *accident) {
    printf("\n--- Accident %08d (%d) ---\n", accident->collision_id, accident->annee);

    for (const Vehicule *v = accident->vehicules; v != NULL; v = v->suivant) {
        printf("  Vehicule %s - trajet : %s\n", v->id[0] ? v->id : "(sans id)", texte_trajet(v->trajet));

        for (const Victime *w = v->victimes; w != NULL; w = w->suivant) {
            printf("     - %s, ", texte_usager(w->type_usager));
            if (w->annee_naissance > 0) {
                printf("%d ans", accident->annee - w->annee_naissance);
            } else {
                printf("age inconnu");
            }
            printf(", %s : %s\n", texte_genre(w->genre), texte_gravite(w->gravite));
        }
    }
}

void menu_crash(const char *fichier_csv) {
    Accident *racine;

    printf("Chargement des accidents...\n");
    if (!charger_accidents(fichier_csv, &racine)) {
        return;
    }

    while (1) {
        printf("\n=== Mode CRASH_DATA ===\n");
        printf("1. Rechercher un accident\n");
        printf("0. Quitter\n");

        int choix = saisir_entier("Choix : ", 0, 1);
        if (choix == 0) {
            printf("Sortie du mode CRASH_DATA.\n");
            break;
        }

        int annee = saisir_entier("Annee (2005-2024) : ", 2005, 2024);
        int id = saisir_entier("Id de l'accident : ", 0, 99999999);

        Accident *accident = avl_chercher(racine, calculer_cle(annee, id));
        if (accident == NULL) {
            printf("\nAucun accident ne correspond a cette recherche.\n");
        } else {
            afficher_accident(accident);
        }
    }

    avl_liberer(racine);
}
