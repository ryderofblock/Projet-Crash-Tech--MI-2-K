#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saisie.h"
#include "age.h"

#define TAILLE_LIGNE 512
#define NB_TRANCHES 10
#define TAILLE_TRANCHE 10
#define LARGEUR_BARRE 30

// alloue un nouveau maillon pour un age qu'on n'a pas encore vu
static NoeudAge *creer_maillon(int age) {
    NoeudAge *n = malloc(sizeof(NoeudAge));
    if (n == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
        return NULL;
    }

    // tout a 0 au depart, on incrementera en lisant le csv
    n->age = age;
    n->nb_conducteurs = 0;
    n->nb_passagers = 0;
    n->nb_pietons = 0;
    n->nb_hommes = 0;
    n->nb_femmes = 0;
    n->suivant = NULL;
    return n;
}

// regarde si l'age existe deja dans la liste, sinon on l'ajoute devant
static NoeudAge *trouver_ou_creer(NoeudAge **tete, int age) {
    NoeudAge *actuel = *tete;
    while (actuel != NULL) {
        if (actuel->age == age) {
            return actuel;
        }
        actuel = actuel->suivant;
    }

    NoeudAge *nouveau = creer_maillon(age);
    if (nouveau == NULL) {
        return NULL;
    }

    // insertion en tete (plus simple et rapide)
    nouveau->suivant = *tete;
    *tete = nouveau;
    return nouveau;
}

// met a jour le type d'usager et le sexe sur le bon maillon
static void compter_usager(NoeudAge *n, int type_usager, int sexe) {
    if (n == NULL) {
        return;
    }

    if (type_usager == 1) {
        n->nb_conducteurs++;
    } else if (type_usager == 2) {
        n->nb_passagers++;
    } else if (type_usager == 3) {
        n->nb_pietons++;
    }

    if (sexe == 1) {
        n->nb_hommes++;
    } else if (sexe == 2) {
        n->nb_femmes++;
    }
}

// lit le csv ligne par ligne et remplit la liste chainee
static NoeudAge *charger_ages(const char *fichier_csv) {
    FILE *f = fopen(fichier_csv, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir %s\n", fichier_csv);
        return NULL;
    }

    NoeudAge *tete = NULL;
    char ligne[TAILLE_LIGNE];
    int premiere_ligne = 1;

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        // on saute l'entete du csv
        if (premiere_ligne) {
            premiere_ligne = 0;
            continue;
        }

        // on copie la ligne car strtok modifie la chaine
        char copie[TAILLE_LIGNE];
        strcpy(copie, ligne);

        char *c_annee = strtok(copie, ";,");
        strtok(NULL, ";,");
        strtok(NULL, ";,");
        char *c_type = strtok(NULL, ";,");
        char *c_sexe = strtok(NULL, ";,");
        char *c_age  = strtok(NULL, ";,");

        if (c_annee == NULL || c_type == NULL || c_sexe == NULL || c_age == NULL) {
            continue;
        }

        int annee = atoi(c_annee);
        int type_usager = atoi(c_type);
        int sexe = atoi(c_sexe);
        int val = atoi(c_age);

        // parfois la colonne contient une annee de naissance au lieu de l'age
        int age = (val > 1800 && annee >= val) ? (annee - val) : val;
        if (age < 0 || age > 120) {
            continue;
        }

        NoeudAge *n = trouver_ou_creer(&tete, age);
        compter_usager(n, type_usager, sexe);
    }

    fclose(f);
    return tete;
}

// affiche le detail d'un seul age
static void afficher_maillon(const NoeudAge *n) {
    int total = n->nb_conducteurs + n->nb_passagers + n->nb_pietons;
    printf("Age %3d | Total: %4d | Cond: %3d | Pass: %3d | Piet: %3d | H: %3d | F: %3d\n",
           n->age, total, n->nb_conducteurs, n->nb_passagers, n->nb_pietons,
           n->nb_hommes, n->nb_femmes);
}

// cherche un age precis dans la liste
static void afficher_age_exact(const NoeudAge *tete, int age_cible) {
    const NoeudAge *actuel = tete;
    while (actuel != NULL) {
        if (actuel->age == age_cible) {
            printf("\n--- Age %d ---\n", age_cible);
            afficher_maillon(actuel);
            return;
        }
        actuel = actuel->suivant;
    }
    printf("\nAucune donnee pour l'age %d.\n", age_cible);
}

// additionne tout ce qu'il y a entre min_age et max_age
static void afficher_tranche(const NoeudAge *tete, int min_age, int max_age) {
    const NoeudAge *actuel = tete;
    int cond = 0, pass = 0, piet = 0, h = 0, f = 0, total_lignes = 0;

    while (actuel != NULL) {
        if (actuel->age >= min_age && actuel->age <= max_age) {
            cond += actuel->nb_conducteurs;
            pass += actuel->nb_passagers;
            piet += actuel->nb_pietons;
            h += actuel->nb_hommes;
            f += actuel->nb_femmes;
            total_lignes++;
        }
        actuel = actuel->suivant;
    }

    printf("\n--- Tranche %d - %d ans ---\n", min_age, max_age);
    if (total_lignes == 0) {
        printf("Aucune donnee dans cette tranche.\n");
        return;
    }

    printf("Total usagers : %d\n", cond + pass + piet);
    printf("  Conducteurs : %d\n", cond);
    printf("  Passagers   : %d\n", pass);
    printf("  Pietons     : %d\n", piet);
    printf("  Hommes      : %d\n", h);
    printf("  Femmes      : %d\n", f);
}

// affiche tous les ages presents dans la liste
static void afficher_tout(const NoeudAge *tete) {
    const NoeudAge *actuel = tete;
    printf("\n--- Tous les ages ---\n");
    while (actuel != NULL) {
        afficher_maillon(actuel);
        actuel = actuel->suivant;
    }
}

// regroupe par tranches de 10 ans et trace des barres de '#' proportionnelles au max
static void afficher_pyramide(const NoeudAge *tete) {
    int totaux[NB_TRANCHES] = {0};
    int max_total = 0;

    const NoeudAge *actuel = tete;
    while (actuel != NULL) {
        int idx = actuel->age / TAILLE_TRANCHE;
        if (idx >= 0 && idx < NB_TRANCHES) {
            totaux[idx] += actuel->nb_conducteurs + actuel->nb_passagers + actuel->nb_pietons;
        }
        actuel = actuel->suivant;
    }

    // on cherche le max pour que la plus grande barre fasse au max LARGEUR_BARRE caracteres
    for (int i = 0; i < NB_TRANCHES; i++) {
        if (totaux[i] > max_total) {
            max_total = totaux[i];
        }
    }

    printf("\n--- Pyramide des ages (0-99 ans) ---\n");
    if (max_total == 0) {
        printf("Aucune donnee disponible.\n");
        return;
    }

    // de 90-99 en haut jusqu'a 0-9 en bas
    for (int i = NB_TRANCHES - 1; i >= 0; i--) {
        int bas = i * TAILLE_TRANCHE;
        int haut = bas + TAILLE_TRANCHE - 1;
        int nb_barres = (totaux[i] * LARGEUR_BARRE) / max_total;

        printf("%2d-%2d | %4d | ", bas, haut, totaux[i]);
        for (int b = 0; b < nb_barres; b++) {
            putchar('#');
        }
        putchar('\n');
    }
}

// resume rapide par grandes categories d'age
static void afficher_grandes_tranches(const NoeudAge *tete) {
    int t0_17 = 0, t18_24 = 0, t25_64 = 0, t65_plus = 0;
    const NoeudAge *actuel = tete;

    while (actuel != NULL) {
        int total = actuel->nb_conducteurs + actuel->nb_passagers + actuel->nb_pietons;
        if (actuel->age <= 17) {
            t0_17 += total;
        } else if (actuel->age <= 24) {
            t18_24 += total;
        } else if (actuel->age <= 64) {
            t25_64 += total;
        } else {
            t65_plus += total;
        }
        actuel = actuel->suivant;
    }

    printf("\n--- Grandes tranches d'age ---\n");
    printf("0-17 ans  : %d\n", t0_17);
    printf("18-24 ans : %d\n", t18_24);
    printf("25-64 ans : %d\n", t25_64);
    printf("65+ ans   : %d\n", t65_plus);
}

// libere toute la liste pour ne pas laisser de fuites sous valgrind
void age_free(NoeudAge *tete) {
    NoeudAge *actuel = tete;
    while (actuel != NULL) {
        NoeudAge *suivant = actuel->suivant;
        free(actuel);
        actuel = suivant;
    }
}

// boucle principale du menu AGE_DATA
void menu_age(const char *fichier_csv) {
    NoeudAge *liste = charger_ages(fichier_csv);
    if (liste == NULL) {
        return;
    }

    int choix;
    while (1) {
        printf("\n=== Mode AGE_DATA ===\n");
        printf("1. Afficher un age exact\n");
        printf("2. Filtrer par tranche d'age\n");
        printf("3. Afficher tous les ages\n");
        printf("4. Afficher la pyramide des ages\n");
        printf("5. Grandes tranches d'age\n");
        printf("0. Quitter\n");

        choix = saisir_entier("Choix : ", 0, 5);
        if (choix == 0) {
            printf("Sortie du mode AGE_DATA.\n");
            break;
        }

        if (choix == 1) {
            int age = saisir_entier("Age (0-120) : ", 0, 120);
            afficher_age_exact(liste, age);
        } else if (choix == 2) {
            int min_age = saisir_entier("Age minimum (0-120) : ", 0, 120);
            int max_age = saisir_entier("Age maximum (0-120) : ", min_age, 120);
            afficher_tranche(liste, min_age, max_age);
        } else if (choix == 3) {
            afficher_tout(liste);
        } else if (choix == 4) {
            afficher_pyramide(liste);
        } else if (choix == 5) {
            afficher_grandes_tranches(liste);
        }
    }

    age_free(liste);
}
