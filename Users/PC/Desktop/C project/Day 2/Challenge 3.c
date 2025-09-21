#include <stdio.h>
#include <stdlib.h>

char a ;


int main()

{

    printf("Bonjour tout le monde ce programme pour pour affichier caractere Voyelle ou Non avec l utilisation de switch!\n");
    printf("Entrer un caractere :");
    scanf("%s",&a);
    switch (a) {
        case 'a':
        case 'A':
        case 'e':
        case 'E':
        case 'i':
        case 'I':
        case 'o':
        case 'O':
        case 'u':
        case 'U':
        case 'y':
        case 'Y':


   printf("%c est une voyelle. ",a);
   break;

    default:
        printf("%c est une consonne.\n", a);

    break;
    }

    return 0;
}
