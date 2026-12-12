#include <stdio.h>
#include "csv.h"
#include "place.h"

// pourcentage sans division par 0
static double pourcentage(unsigned int partie, unsigned int total) {
    return (total == 0) ? 0.0 : 100.0 * partie / total;
}

void mode_place_du_mort(const char *fichier_csv) {
    LecteurCsv lecteur;
    Enregistrement ligne;
    StatutCsv statut;
    unsigned int tues = 0;
    unsigned int conducteurs = 0;
    unsigned int passagers_avant = 0;
    unsigned int pietons = 0;
    unsigned int autres = 0;

    if (!csv_ouvrir(&lecteur, fichier_csv)) {
        return;
    }

    // on ne garde que les personnes tuees, et on regarde ou elles etaient placees
    while ((statut = csv_suivant(&lecteur, &ligne)) == CSV_OK) {
        if (ligne.gravite != GRAVITE_TUE) {
            continue;
        }
        tues++;
        if (ligne.place == 1) {
            conducteurs++;
        } else if (ligne.place == 2) {
            passagers_avant++;
        } else if (ligne.place == 10) {
            pietons++;
        } else {
            autres++;
        }
    }

    csv_fermer(&lecteur);

    if (statut == CSV_ERREUR) {
        return;
    }

    printf("\n=== Mode PLACE_DU_MORT ===\n");
    if (tues == 0) {
        printf("Aucune personne tuee dans ce fichier.\n");
        return;
    }

    printf("Personnes tuees : %u\n", tues);
    printf("  Conducteur     : %7u  (%5.1f %%)\n", conducteurs, pourcentage(conducteurs, tues));
    printf("  Passager avant : %7u  (%5.1f %%)\n", passagers_avant, pourcentage(passagers_avant, tues));
    printf("  Pieton         : %7u  (%5.1f %%)\n", pietons, pourcentage(pietons, tues));
    printf("  Autre place    : %7u  (%5.1f %%)\n", autres, pourcentage(autres, tues));
    printf("\n%.1f %% des personnes tuees etaient a la place du passager avant.\n",
           pourcentage(passagers_avant, tues));
}

