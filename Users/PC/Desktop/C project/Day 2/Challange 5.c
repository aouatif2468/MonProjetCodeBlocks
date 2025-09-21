#include <stdio.h>

int main() {
    int annee;
    int choix;
    const int joursParAn = 365;
    const int joursParMois = 30;

    printf("Entrez une année : ");
    scanf("%d", &annee);

    do {
        printf("\n--- Menu de conversion ---\n");
        printf("1. Mois\n");
        printf("2. Jours\n");
        printf("3. Heures\n");
        printf("4. Minutes\n");
        printf("5. Secondes\n");
        printf("6. Quitter\n");
        printf("Choisissez une option : ");
        scanf("%d", &choix);

        switch(choix) {
            case 1:
                printf("%d annee(s) = %d mois\n", annee, annee * 12);
                break;
            case 2:
                printf("%d annee(s) = %d jours\n", annee, annee * joursParAn);
                break;
            case 3:
                printf("%d annee(s) = %d heures\n", annee, annee * joursParAn * 24);
                break;
            case 4:
                printf("%d annee(s) = %d minutes\n", annee, annee * joursParAn * 24 * 60);

                break;
            case 5:
                printf("%d annee(s) = %d secondes\n", annee, annee * joursParAn * 24 * 60 * 60);
                break;
            case 6:
                printf("Au revoir!\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
        }

    } while (choix != 6);

    return 0;
}
