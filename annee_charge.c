#include <stdio.h>
#include <string.h>
#include "annee.h"
#include "csv.h"

/* Lit tout le fichier avec csv_suivant et remplit le tableau stats.
 * Une ligne = une victime : on compte un nouvel accident seulement
 * quand le couple (année, id_collision) change d'une ligne à l'autre.
 * Renvoie 1 si succès, 0 si erreur (message déjà affiché). */
int charger_annees(const char *fichier_csv, StatsAnnee stats[NB_ANNEES])
{
    LecteurCsv lecteur;
    Enregistrement ligne;
    StatutCsv statut;
    int annee_prec = 0; // année de la ligne précédente
    int id_prec = 0;    // id_collision de la ligne précédente
    int premiere = 1;   // 1 tant qu'on n'a lu aucune ligne
    int nb_lignes = 0;

    memset(stats, 0, sizeof(StatsAnnee) * NB_ANNEES); // tout le tableau à 0

    if (!csv_ouvrir(&lecteur, fichier_csv))
    {
        return 0;
    }

    while ((statut = csv_suivant(&lecteur, &ligne)) == CSV_OK)
    {
        if (ligne.annee < ANNEE_MIN || ligne.annee > ANNEE_MAX)
        {
            fprintf(stderr, "Erreur ligne %d : annee %d hors de la periode %d-%d\n",
                    lecteur.num_ligne, ligne.annee, ANNEE_MIN, ANNEE_MAX);
            csv_fermer(&lecteur);
            return 0;
        }

        StatsAnnee *s = &stats[ligne.annee - ANNEE_MIN]; // la case de cette année

        // Nouvel accident si l'année ou l'id change par rapport à la ligne précédente
        if (premiere || ligne.annee != annee_prec || ligne.id_collision != id_prec)
        {
            s->nb_accidents++;
            annee_prec = ligne.annee;
            id_prec = ligne.id_collision;
            premiere = 0;
        }

        s->nb_victimes[ligne.gravite - 1]++; // gravité 1 à 4 -> case 0 à 3
        nb_lignes++;
    }

    csv_fermer(&lecteur);

    if (statut == CSV_ERREUR)
    {
        return 0;
    }
    if (nb_lignes == 0)
    {
        fprintf(stderr, "Erreur : le fichier %s ne contient aucune donnee\n", fichier_csv);
        return 0;
    }
    return 1;
}
