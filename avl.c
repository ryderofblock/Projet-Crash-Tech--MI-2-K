#include <stdio.h>
#include <stdlib.h>
#include "crash.h"

unsigned long long calculer_cle(int annee, int id_collision) {
    return (unsigned long long)annee * 100000000ULL + (unsigned long long)id_collision; // ULL : sinon débordement
}

int avl_hauteur(const Accident *noeud) {
    return (noeud == NULL) ? 0 : noeud->hauteur;
}

static int maximum(int a, int b) {
    return (a > b) ? a : b;
}

static void mettre_a_jour_hauteur(Accident *noeud) {
    noeud->hauteur = (signed char)(1 + maximum(avl_hauteur(noeud->gauche), avl_hauteur(noeud->droite)));
}

static int facteur_equilibre(const Accident *noeud) {
    return avl_hauteur(noeud->gauche) - avl_hauteur(noeud->droite);
}

static Accident *rotation_droite(Accident *y) {
    Accident *x = y->gauche;
    y->gauche = x->droite;
    x->droite = y;
    mettre_a_jour_hauteur(y);
    mettre_a_jour_hauteur(x);
    return x;
}

static Accident *rotation_gauche(Accident *x) {
    Accident *y = x->droite;
    x->droite = y->gauche;
    y->gauche = x;
    mettre_a_jour_hauteur(x);
    mettre_a_jour_hauteur(y);
    return y;
}

static Accident *equilibrer(Accident *noeud) {
    int facteur = facteur_equilibre(noeud);

    if (facteur > 1) {
        if (facteur_equilibre(noeud->gauche) < 0) {
            noeud->gauche = rotation_gauche(noeud->gauche);
        }
        return rotation_droite(noeud);
    }
    if (facteur < -1) {
        if (facteur_equilibre(noeud->droite) > 0) {
            noeud->droite = rotation_droite(noeud->droite);
        }
        return rotation_gauche(noeud);
    }
    return noeud;
}

static Accident *creer_accident(int annee, int id_collision) {
    Accident *nouveau = malloc(sizeof(Accident));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante\n");
        exit(EXIT_FAILURE);
    }
    nouveau->cle = calculer_cle(annee, id_collision);
    nouveau->annee = (short)annee;
    nouveau->id_collision = id_collision;
    nouveau->hauteur = 1;
    nouveau->vehicules = NULL;
    nouveau->gauche = NULL;
    nouveau->droite = NULL;
    return nouveau;
}

// *trouve reçoit le noeud de l'accident (nouveau ou déjà présent)
Accident *avl_inserer(Accident *noeud, int annee, int id_collision, Accident **trouve) {
    unsigned long long cle = calculer_cle(annee, id_collision);

    if (noeud == NULL) {
        *trouve = creer_accident(annee, id_collision);
        return *trouve;
    }
    if (cle < noeud->cle) {
        noeud->gauche = avl_inserer(noeud->gauche, annee, id_collision, trouve);
    } else if (cle > noeud->cle) {
        noeud->droite = avl_inserer(noeud->droite, annee, id_collision, trouve);
    } else {
        *trouve = noeud;
        return noeud;
    }
    mettre_a_jour_hauteur(noeud);
    return equilibrer(noeud);
}

Accident *avl_chercher(Accident *racine, unsigned long long cle) {
    while (racine != NULL && racine->cle != cle) {
        racine = (cle < racine->cle) ? racine->gauche : racine->droite;
    }
    return racine;
}

static void liberer_victimes(Victime *victime) {
    while (victime != NULL) {
        Victime *suivante = victime->suivant;
        free(victime);
        victime = suivante;
    }
}

static void liberer_vehicules(Vehicule *vehicule) {
    while (vehicule != NULL) {
        Vehicule *suivant = vehicule->suivant;
        liberer_victimes(vehicule->victimes);
        free(vehicule);
        vehicule = suivant;
    }
}

void avl_liberer(Accident *racine) {
    if (racine == NULL) {
        return;
    }
    avl_liberer(racine->gauche);
    avl_liberer(racine->droite);
    liberer_vehicules(racine->vehicules);
    free(racine);
}
