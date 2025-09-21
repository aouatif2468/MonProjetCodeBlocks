#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
  int main(){
char m;
setlocale(LC_ALL, "fr_FR");
  printf("Ce programme et pour le formatage de la Date.! \n ");
  setlocale(LC_ALL, "fr_FR");
  printf("Entrez une date au format 15/09/2012 : ");
  scanf("%c",&m);
  if (m >='a' && m <='z'){
        printf("Il fait partir des alphabets, Minuscule. ");



  return 0;
  }
