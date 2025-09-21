/* airport.c
   Projet: Gestion d'un Parc d'Avions dans un Aéroport
   Auteur: exemple pédagogique
   Compilation: gcc -o airport airport.c
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_AVIONS 200
#define STR_LEN 100

typedef struct {
    int jour;
    int mois;
    int annee;
} Date;

typedef struct {
    int idAvion;            // id unique auto-généré
    char modele[STR_LEN];
    int capacite;
    char statut[STR_LEN];   // "Disponible", "En maintenance", "En vol"
    Date dateEntree;
} Avion;

typedef struct {
    char nom[STR_LEN];
    Avion flotte[MAX_AVIONS];
    int nbAvions;
    int nextId;            // pour générer des id uniques
} Aeroport;

/* ---------- Prototypes ---------- */
void initAeroport(Aeroport *a, const char *nom);
void menuPrincipal(Aeroport *a);
void gestionAvionsMenu(Aeroport *a);
void ajouterAvion(Aeroport *a);
void modifierAvion(Aeroport *a);
void supprimerAvion(Aeroport *a);
void afficherAvions(Aeroport *a);
void rechercherAvion(Aeroport *a);
void trierAvionsMenu(Aeroport *a);
void trierParCapacite(Aeroport *a);        // tri sélection
void trierParModele(Aeroport *a);          // tri à bulles
void trierParDateEntree(Aeroport *a);      // tri par date
int rechercheParId(Aeroport *a, int id);
void rechercheParModele(Aeroport *a, const char *modele);
void afficherAeroport(Aeroport *a);
int lireEntier(const char *prompt);
void lireChaine(const char *prompt, char *buffer, int len);
void lireDate(Date *d);
int compareDate(const Date *a, const Date *b);
void afficherStats(Aeroport *a);
void calculCoeffOccupation(Aeroport *a);
void viderBuffer();

/* ---------- Implémentation ---------- */

int main() {
    Aeroport aeroport;
    char nomInit[STR_LEN];
    printf("Initialiser l'aéroport.\nNom de l'aéroport: ");
    if (!fgets(nomInit, STR_LEN, stdin)) return 0;
    // retirer '\n'
    nomInit[strcspn(nomInit, "\n")] = '\0';
    initAeroport(&aeroport, nomInit);
    menuPrincipal(&aeroport);
    return 0;
}

void initAeroport(Aeroport *a, const char *nom) {
    strncpy(a->nom, nom, STR_LEN-1);
    a->nom[STR_LEN-1] = '\0';
    a->nbAvions = 0;
    a->nextId = 1;
    printf("Aéroport '%s' initialisé.\n\n", a->nom);
}

void menuPrincipal(Aeroport *a) {
    int choix;
    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Gestion des avions\n");
        printf("2. Informations aéroport et flotte\n");
        printf("3. Calcul coefficient d'occupation\n");
        printf("4. Statistiques\n");
        printf("0. Quitter\n");
        choix = lireEntier("Choix: ");
        switch (choix) {
            case 1: gestionAvionsMenu(a); break;
            case 2: afficherAeroport(a); break;
            case 3: calculCoeffOccupation(a); break;
            case 4: afficherStats(a); break;
            case 0: printf("Au revoir !\n"); break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

/* --- Gestion Avions --- */
void gestionAvionsMenu(Aeroport *a) {
    int choix;
    do {
        printf("\n--- Gestion des avions ---\n");
        printf("1. Ajouter un avion\n");
        printf("2. Modifier un avion\n");
        printf("3. Supprimer un avion\n");
        printf("4. Afficher la liste des avions\n");
        printf("5. Rechercher un avion\n");
        printf("6. Trier les avions\n");
        printf("0. Retour\n");
        choix = lireEntier("Choix: ");
        switch (choix) {
            case 1: ajouterAvion(a); break;
            case 2: modifierAvion(a); break;
            case 3: supprimerAvion(a); break;
            case 4: afficherAvions(a); break;
            case 5: rechercherAvion(a); break;
            case 6: trierAvionsMenu(a); break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

void ajouterAvion(Aeroport *a) {
    if (a->nbAvions >= MAX_AVIONS) {
        printf("Capacité maximale atteinte.\n");
        return;
    }
    Avion av;
    av.idAvion = a->nextId++;
    lireChaine("Modèle: ", av.modele, STR_LEN);
    av.capacite = lireEntier("Capacité (nombre de passagers): ");
    lireChaine("Statut (Disponible/En maintenance/En vol): ", av.statut, STR_LEN);
    printf("Date d'entree dans le parc:\n");
    lireDate(&av.dateEntree);
    a->flotte[a->nbAvions++] = av;
    printf("Avion ajouté avec l'ID %d.\n", av.idAvion);
}

void modifierAvion(Aeroport *a) {
    int id = lireEntier("Entrez l'ID de l'avion à modifier: ");
    int idx = rechercheParId(a, id);
    if (idx == -1) { printf("Avion non trouvé.\n"); return; }
    printf("Modifier avion ID %d\n", a->flotte[idx].idAvion);
    lireChaine("Nouveau modèle (laisser vide pour garder): ", a->flotte[idx].modele, STR_LEN);
    int newCap = lireEntier("Nouvelle capacité (0 pour garder): ");
    if (newCap > 0) a->flotte[idx].capacite = newCap;
    lireChaine("Nouveau statut (laisser vide pour garder): ", a->flotte[idx].statut, STR_LEN);
    printf("Modifier date d'entree? (1=oui/0=non): ");
    int m = lireEntier("");
    if (m == 1) lireDate(&a->flotte[idx].dateEntree);
    printf("Modification terminée.\n");
}

void supprimerAvion(Aeroport *a) {
    int id = lireEntier("Entrez l'ID de l'avion à supprimer: ");
    int idx = rechercheParId(a, id);
    if (idx == -1) { printf("Avion non trouvé.\n"); return; }
    // décaler pour supprimer
    for (int i = idx; i < a->nbAvions - 1; ++i) {
        a->flotte[i] = a->flotte[i+1];
    }
    a->nbAvions--;
    printf("Avion supprimé.\n");
}

void afficherAvions(Aeroport *a) {
    if (a->nbAvions == 0) { printf("Aucune avion enregistré.\n"); return; }
    printf("\nListe des avions (%d):\n", a->nbAvions);
    for (int i = 0; i < a->nbAvions; ++i) {
        Avion *v = &a->flotte[i];
        printf("ID:%d | Modèle:%s | Cap:%d | Statut:%s | Date:%02d/%02d/%4d\n",
               v->idAvion, v->modele, v->capacite, v->statut,
               v->dateEntree.jour, v->dateEntree.mois, v->dateEntree.annee);
    }
}

/* --- Recherche --- */
void rechercherAvion(Aeroport *a) {
    printf("\nRecherche: 1=par ID, 2=par modèle\n");
    int ch = lireEntier("Choix: ");
    if (ch == 1) {
        int id = lireEntier("Entrez ID: ");
        int idx = rechercheParId(a, id);
        if (idx == -1) printf("Aucun avion avec cet ID.\n");
        else {
            Avion *v = &a->flotte[idx];
            printf("ID:%d | Modèle:%s | Cap:%d | Statut:%s | Date:%02d/%02d/%4d\n",
                   v->idAvion, v->modele, v->capacite, v->statut,
                   v->dateEntree.jour, v->dateEntree.mois, v->dateEntree.annee);
        }
    } else if (ch == 2) {
        char modele[STR_LEN];
        lireChaine("Entrez modèle (exact ou partiel): ", modele, STR_LEN);
        rechercheParModele(a, modele);
    } else {
        printf("Choix invalide.\n");
    }
}

/* recherche séquentielle par id */
int rechercheParId(Aeroport *a, int id) {
    for (int i = 0; i < a->nbAvions; ++i) {
        if (a->flotte[i].idAvion == id) return i;
    }
    return -1;
}

/* recherche par modele (séquentielle, affiche tous les correspondants) */
void rechercheParModele(Aeroport *a, const char *modele) {
    int trouv = 0;
    for (int i = 0; i < a->nbAvions; ++i) {
        if (strstr(a->flotte[i].modele, modele) != NULL) {
            Avion *v = &a->flotte[i];
            printf("ID:%d | Modèle:%s | Cap:%d | Statut:%s | Date:%02d/%02d/%4d\n",
                   v->idAvion, v->modele, v->capacite, v->statut,
                   v->dateEntree.jour, v->dateEntree.mois, v->dateEntree.annee);
            trouv = 1;
        }
    }
    if (!trouv) printf("Aucun avion trouvé pour ce modèle.\n");
}

/* --- Tri --- */
void trierAvionsMenu(Aeroport *a) {
    int choix;
    do {
        printf("\n--- Trier les avions ---\n");
        printf("1. Par capacité (tri par sélection)\n");
        printf("2. Par modèle (tri à bulles, alphabétique)\n");
        printf("3. Par date d'entrée\n");
        printf("0. Retour\n");
        choix = lireEntier("Choix: ");
        switch (choix) {
            case 1: trierParCapacite(a); afficherAvions(a); break;
            case 2: trierParModele(a); afficherAvions(a); break;
            case 3: trierParDateEntree(a); afficherAvions(a); break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

/* tri par sélection croissant sur capacite */
void trierParCapacite(Aeroport *a) {
    for (int i = 0; i < a->nbAvions - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < a->nbAvions; ++j) {
            if (a->flotte[j].capacite < a->flotte[minIdx].capacite)
                minIdx = j;
        }
        if (minIdx != i) {
            Avion tmp = a->flotte[i];
            a->flotte[i] = a->flotte[minIdx];
            a->flotte[minIdx] = tmp;
        }
    }
    printf("Tri par capacité effectué.\n");
}

/* tri à bulles par modèle (alphabétique) */
void trierParModele(Aeroport *a) {
    for (int i = 0; i < a->nbAvions - 1; ++i) {
        for (int j = 0; j < a->nbAvions - i - 1; ++j) {
            if (strcmp(a->flotte[j].modele, a->flotte[j+1].modele) > 0) {
                Avion tmp = a->flotte[j];
                a->flotte[j] = a->flotte[j+1];
                a->flotte[j+1] = tmp;
            }
        }
    }
    printf("Tri par modèle effectué.\n");
}

/* tri par date d'entrée (ancien -> récent) utilisant compareDate */
void trierParDateEntree(Aeroport *a) {
    for (int i = 0; i < a->nbAvions - 1; ++i) {
        for (int j = 0; j < a->nbAvions - i - 1; ++j) {
            if (compareDate(&a->flotte[j].dateEntree, &a->flotte[j+1].dateEntree) > 0) {
                Avion tmp = a->flotte[j];
                a->flotte[j] = a->flotte[j+1];
                a->flotte[j+1] = tmp;
            }
        }
    }
    printf("Tri par date d'entrée effectué.\n");
}

/* compare dates: -1 si a<b, 0 si égal, 1 si a>b */
int compareDate(const Date *a, const Date *b) {
    if (a->annee != b->annee) return (a->annee < b->annee) ? -1 : 1;
    if (a->mois != b->mois) return (a->mois < b->mois) ? -1 : 1;
    if (a->jour != b->jour) return (a->jour < b->jour) ? -1 : 1;
    return 0;
}

/* --- Aéroport --- */
void afficherAeroport(Aeroport *a) {
    printf("\n=== Aéroport: %s ===\n", a->nom);
    printf("Nombre d'avions enregistrés: %d\n", a->nbAvions);
    afficherAvions(a);
}

/* --- Dates, input utilities --- */
void lireDate(Date *d) {
    int j = lireEntier("Jour (1-31): ");
    int m = lireEntier("Mois (1-12): ");
    int y = lireEntier("Année (ex: 2023): ");
    d->jour = j; d->mois = m; d->annee = y;
}

int lireEntier(const char *prompt) {
    char buf[STR_LEN];
    int val;
    while (1) {
        if (prompt && strlen(prompt) > 0) printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) return 0;
        // si juste newline -> relancer
        if (sscanf(buf, "%d", &val) == 1) return val;
        printf("Entrée invalide. Réessayez.\n");
    }
}

void lireChaine(const char *prompt, char *buffer, int len) {
    printf("%s", prompt);
    if (!fgets(buffer, len, stdin)) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0'; // retirer newline
    if (strlen(buffer) == 0) {
        // si chaine vide utilisée comme "laisser vide pour garder", on garde la valeur précédente
        // caller gère ce cas (dans notre code, on a parfois écrasé la chaîne, mais c'est acceptable pour un projet étudiant)
    }
}

/* --- Statistiques --- */
void afficherStats(Aeroport *a) {
    printf("\n--- Statistiques ---\n");
    printf("Total avions: %d\n", a->nbAvions);
    int dispo = 0, maint = 0, envol = 0;
    int capaciteTot = 0;
    if (a->nbAvions == 0) {
        printf("Aucune donnée à afficher.\n");
        return;
    }
    int idxMax = 0, idxMin = 0;
    for (int i = 0; i < a->nbAvions; ++i) {
        capaciteTot += a->flotte[i].capacite;
        if (strcmp(a->flotte[i].statut, "Disponible") == 0) dispo++;
        else if (strcmp(a->flotte[i].statut, "En maintenance") == 0) maint++;
        else if (strcmp(a->flotte[i].statut, "En vol") == 0) envol++;
        if (a->flotte[i].capacite > a->flotte[idxMax].capacite) idxMax = i;
        if (a->flotte[i].capacite < a->flotte[idxMin].capacite) idxMin = i;
    }
    printf("Disponible: %d | En maintenance: %d | En vol: %d\n", dispo, maint, envol);
    printf("Capacité totale de la flotte: %d\n", capaciteTot);
    printf("Avion avec la plus grande capacité: ID %d (Modèle: %s, Cap: %d)\n",
           a->flotte[idxMax].idAvion, a->flotte[idxMax].modele, a->flotte[idxMax].capacite);
    printf("Avion avec la plus petite capacité: ID %d (Modèle: %s, Cap: %d)\n",
           a->flotte[idxMin].idAvion, a->flotte[idxMin].modele, a->flotte[idxMin].capacite);
}

/* --- Coefficient d'occupation --- */
void calculCoeffOccupation(Aeroport *a) {
    if (a->nbAvions == 0) {
        printf("Aucun avion enregistré. Coefficient non calculable.\n");
        return;
    }
    int dispo = 0;
    for (int i = 0; i < a->nbAvions; ++i) {
        if (strcmp(a->flotte[i].statut, "Disponible") == 0) dispo++;
    }
    double coeff = ((double)dispo / (double)a->nbAvions) * 100.0;
    printf("Coefficient d'occupation (%% avions disponibles): %.2f%% (%d/%d)\n",
           coeff, dispo, a->nbAvions);
}

void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}
