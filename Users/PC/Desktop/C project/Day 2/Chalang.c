#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
  int main(){
float A;
setlocale(LC_ALL, "fr_FR");
  printf("Ce programme pour afficher si une valeur Positif, Négatif ou Nul ! \n ");
  printf("Entrez une valeur A : ");
  scanf("%f",&A);
  if (A > 0){
            printf("Le nombre %f est positif. ",A);
  } else if(A<0){
     setlocale(LC_ALL, "fr_FR");
            printf("Le nombre %f est négatif. ",A);
  } else {
      setlocale(LC_ALL, "fr_FR");
  printf("le nombre est égal à zéro Nul.");
  }


  return 0;
  }
