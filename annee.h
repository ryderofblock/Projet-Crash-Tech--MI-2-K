#ifndef ANNEE_H
#define ANNEE_H

#define ANNEE_MIN   2005
#define ANNEE_MAX   2024
#define NB_ANNEES   (ANNEE_MAX - ANNEE_MIN + 1)   // 20 années
#define NB_GRAVITES 4

// Statistiques d'une année (la case i du tableau = l'année ANNEE_MIN + i)
typedef struct {
    unsigned int nb_accidents;                // nombre d'accidents distincts
    unsigned int nb_victimes[NB_GRAVITES];    // nb_victimes[g - 1] = victimes de gravité g
} StatsAnnee;

// Lit le fichier et remplit le tableau stats. Renvoie 1 si oui, 0 si non.
int charger_annees(const char *fichier_csv, StatsAnnee stats[NB_ANNEES]);

void menu_annee(const char *fichier_csv);  //lance année dans le csv

#endif
