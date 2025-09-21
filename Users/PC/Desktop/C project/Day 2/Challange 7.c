#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
  int main(){
char c;
setlocale(LC_ALL, "fr_FR");
  printf("Ce programme pour pour vérifier si le caractère donné est un alphabet majuscule ou non en utilisant l'instruction conditionnelle  ! \n ");
  setlocale(LC_ALL, "fr_FR");
  printf("Entrez une caractère c : ");
  scanf("%c",&c);
  if (c >= 'A' && c <= 'Z'){
            printf("%c est une caractère majuscule son code (ASCII=%d). ",c,c);
  } else {
  printf("%c est une caractère minscule son code (ASCII=%d). ",c,c);
  }


  return 0;
  }
