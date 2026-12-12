#include <stdio.h>
#include "csv.h"
#include "place.h"

// pourcentage sans division par 0
static double pourcentage(unsigned int partie, unsigned int total) {
    return (total == 0) ? 0.0 : 100.0 * partie / total;
}

void mode_place_du_mort(const char *fichier_csv) {
    CsvReader lecteur;
    Record ligne;
    CsvStatus statut;
    unsigned int tues = 0;
    unsigned int conducteurs = 0;
    unsigned int passagers_avant = 0;
    unsigned int pietons = 0;
    unsigned int autres = 0;

    if (!csv_open(&lecteur, fichier_csv)) {
        return;
    }

    // on ne garde que les personnes tuees, et on regarde ou elles etaient placees
    while ((statut = csv_next(&lecteur, &ligne)) == CSV_OK) {
        if (ligne.severity != SEVERITY_KILLED) {
            continue;
        }
        tues++;
        if (ligne.location == 1) {
            conducteurs++;
        } else if (ligne.location == 2) {
            passagers_avant++;
        } else if (ligne.location == 10) {
            pietons++;
        } else {
            autres++;
        }
    }

    csv_close(&lecteur);

    if (statut == CSV_ERROR) {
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
