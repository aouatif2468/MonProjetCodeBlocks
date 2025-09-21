#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
  int main(){
char m;
setlocale(LC_ALL, "fr_FR");
  printf("Ce programme et pour la vérification d'Alphabet.! \n ");
  setlocale(LC_ALL, "fr_FR");
  printf("Entrez une caractere : ");
  scanf("%c",&m);
  if (m >='a' && m <='z'){
        printf("Il fait partir des alphabets, Minuscule. ");
  }else if (m >= 'A' &&  m <='Z'){
   printf("Il fait partir des alphabets, Majuscule. ");
  } else {
  printf("Il ne fait pas partir a des alphabets. ");
  }


  return 0;
  }
