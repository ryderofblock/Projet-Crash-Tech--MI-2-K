#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saisie.h"
#include "csv.h"
#include "age.h"

#define NB_TRANCHES 10
#define TAILLE_TRANCHE 10
#define LARGEUR_BARRE 30

// alloue un nouveau maillon pour un age qu'on n'a pas encore vu
static NoeudAge *creer_maillon(int age) {
    NoeudAge *n = malloc(sizeof(NoeudAge));
    if (n == NULL) {
        fprintf(stderr, "Erreur : allocation memoire impossible.\n");
        return NULL;
    }

    // tout a 0 au depart, on incrementera en lisant le csv
    n->age = age;
    n->nb_conducteurs = 0;
    n->nb_passagers = 0;
    n->nb_pietons = 0;
    n->nb_hommes = 0;
    n->nb_femmes = 0;
    for (int t = 0; t < 4; t++) {
        for (int g = 0; g < 3; g++) {
            n->nb_croise[t][g] = 0;
        }
    }
    n->suivant = NULL;
    return n;
}

// regarde si l'age existe deja dans la liste, sinon on l'ajoute
// la liste reste triee par age croissant
static NoeudAge *trouver_ou_creer(NoeudAge **tete, int age) {
    NoeudAge *precedent = NULL;
    NoeudAge *actuel = *tete;
    while (actuel != NULL && actuel->age < age) {
        precedent = actuel;
        actuel = actuel->suivant;
    }
    if (actuel != NULL && actuel->age == age) {
        return actuel;
    }

    NoeudAge *nouveau = creer_maillon(age);
    if (nouveau == NULL) {
        return NULL;
    }

    // insertion entre precedent et actuel
    nouveau->suivant = actuel;
    if (precedent == NULL) {
        *tete = nouveau;
    } else {
        precedent->suivant = nouveau;
    }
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

    // comptage croise pour pouvoir filtrer (ex : femmes pietonnes)
    int t = (type_usager >= 1 && type_usager <= 3) ? type_usager : 0;
    int g = (sexe == 1 || sexe == 2) ? sexe : 0;
    n->nb_croise[t][g]++;
}

// lit le csv avec csv_suivant et remplit la liste chainee
static NoeudAge *charger_ages(const char *fichier_csv) {
    LecteurCsv lecteur;
    Enregistrement ligne;
    StatutCsv statut;
    NoeudAge *tete = NULL;

    if (!csv_ouvrir(&lecteur, fichier_csv)) {
        return NULL;
    }

    while ((statut = csv_suivant(&lecteur, &ligne)) == CSV_OK) {
        // annee de naissance non renseignee : on ne peut pas calculer l'age
        if (ligne.annee_naissance == CSV_VIDE) {
            continue;
        }
        int age = ligne.annee - ligne.annee_naissance;
        if (age < 0 || age > 120) {
            continue;
        }

        NoeudAge *n = trouver_ou_creer(&tete, age);
        compter_usager(n, ligne.type_usager, ligne.genre);
    }

    csv_fermer(&lecteur);

    if (statut == CSV_ERREUR) {
        age_liberer(tete);
        return NULL;
    }
    if (tete == NULL) {
        fprintf(stderr, "Erreur : le fichier %s ne contient aucune donnee d'age exploitable\n", fichier_csv);
    }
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
    int somme = 0;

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
        somme += totaux[i];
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

        printf("%2d-%2d | %6d | %5.1f %% | ", bas, haut, totaux[i], 100.0 * totaux[i] / somme);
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

// nombre de victimes d'un maillon qui passent les filtres (0 = pas de filtre)
static int compter_filtre(const NoeudAge *n, int type_filtre, int genre_filtre) {
    int total = 0;
    for (int t = 0; t < 4; t++) {
        for (int g = 0; g < 3; g++) {
            if ((type_filtre == 0 || t == type_filtre) && (genre_filtre == 0 || g == genre_filtre)) {
                total += n->nb_croise[t][g];
            }
        }
    }
    return total;
}

static const char *nom_type(int type_filtre) {
    switch (type_filtre) {
        case 1: return "conducteurs";
        case 2: return "passagers";
        case 3: return "pietons";
        default: return "tous les usagers";
    }
}

static const char *nom_genre(int genre_filtre) {
    switch (genre_filtre) {
        case 1: return "hommes";
        case 2: return "femmes";
        default: return "tous les genres";
    }
}

// la plus grande valeur (nb_max) a une barre de LARGEUR_BARRE caracteres
static void afficher_ligne_pourcentage(const char *etiquette, int nb, int total, int nb_max) {
    double pct = 100.0 * nb / total;
    int nb_barres = (nb * LARGEUR_BARRE) / nb_max;
    printf("%-9s | %6d | %5.1f %% | ", etiquette, nb, pct);
    for (int b = 0; b < nb_barres; b++) {
        putchar('#');
    }
    putchar('\n');
}

// pyramide des ages en pourcentages, avec filtres type d'usager et genre
static void afficher_pyramide_filtree(const NoeudAge *tete) {
    printf("Type d'usager : 0. Tous  1. Conducteurs  2. Passagers  3. Pietons\n");
    int type_filtre = saisir_entier("Type : ", 0, 3);
    printf("Genre : 0. Tous  1. Hommes  2. Femmes\n");
    int genre_filtre = saisir_entier("Genre : ", 0, 2);
    printf("Affichage : 1. Par age  2. Par tranche de 10 ans\n");
    int affichage = saisir_entier("Affichage : ", 1, 2);

    // total des victimes qui passent les filtres, pour calculer les pourcentages
    int total = 0;
    for (const NoeudAge *n = tete; n != NULL; n = n->suivant) {
        total += compter_filtre(n, type_filtre, genre_filtre);
    }

    printf("\n--- Repartition par age : %s, %s ---\n", nom_type(type_filtre), nom_genre(genre_filtre));
    if (total == 0) {
        printf("Aucune victime ne correspond a ces filtres.\n");
        return;
    }
    printf("Total : %d victime(s)\n", total);

    char etiquette[16];
    if (affichage == 1) {
        int nb_max = 0;
        for (const NoeudAge *n = tete; n != NULL; n = n->suivant) {
            int nb = compter_filtre(n, type_filtre, genre_filtre);
            if (nb > nb_max) {
                nb_max = nb;
            }
        }
        // la liste est triee : on affiche les ages dans l'ordre
        for (const NoeudAge *n = tete; n != NULL; n = n->suivant) {
            int nb = compter_filtre(n, type_filtre, genre_filtre);
            if (nb > 0) {
                snprintf(etiquette, sizeof etiquette, "%d ans", n->age);
                afficher_ligne_pourcentage(etiquette, nb, total, nb_max);
            }
        }
    } else {
        int tranches[13] = {0}; // 0-9, 10-19, ..., 120
        for (const NoeudAge *n = tete; n != NULL; n = n->suivant) {
            tranches[n->age / TAILLE_TRANCHE] += compter_filtre(n, type_filtre, genre_filtre);
        }
        int nb_max = 0;
        for (int i = 0; i < 13; i++) {
            if (tranches[i] > nb_max) {
                nb_max = tranches[i];
            }
        }
        for (int i = 12; i >= 0; i--) {
            if (tranches[i] > 0) {
                snprintf(etiquette, sizeof etiquette, "%d-%d", i * TAILLE_TRANCHE, i * TAILLE_TRANCHE + TAILLE_TRANCHE - 1);
                afficher_ligne_pourcentage(etiquette, tranches[i], total, nb_max);
            }
        }
    }
}

// libere toute la liste pour ne pas laisser de fuites sous valgrind
void age_liberer(NoeudAge *tete) {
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
        printf("6. Pyramide en pourcentages (avec filtres type / genre)\n");
        printf("0. Quitter\n");

        choix = saisir_entier("Choix : ", 0, 6);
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
        } else if (choix == 6) {
            afficher_pyramide_filtree(liste);
        }
    }

    age_liberer(liste);
}
