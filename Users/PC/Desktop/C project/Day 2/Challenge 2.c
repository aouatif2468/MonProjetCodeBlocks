#include <stdio.h>
#include <stdlib.h>

int n,a,Somme,S ;


int main()

{

    printf("Bonjour tout le monde ce programme pour calculer la Somme de Deux Valeurs!\n");
    printf("Entrer un nombre :");
    scanf("%d",&n);
    printf("Entrer un nombre :");
    scanf("%d",&a);
    if (a == n){
         Somme = a+n;
        printf("La somme est :%d",Somme);
    }else{
     S= (a+n) * 3;
        printf("Le nombre pas identique alors le triple est :%d",S);
    }

    return 0;
}
