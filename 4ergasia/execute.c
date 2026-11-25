#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    if (system("gcc -c libLista.c -o libLista.o") == 0)
        fprintf(stdout,"\nΕπιτυχής μεταγλώττιση του πηγαίου αρχείου της βιβλιοθήκης.\n");

    if (system("ar rcs libLista.a libLista.o") == 0)
        fprintf(stdout,"\nΕπιτυχής δημιουργία της βιβλιοθήκης\n");

    if (system("gcc lista.c -o lista -L. -l:libLista.a") == 0)
        fprintf(stdout,"\nΕπιτυχής μεταγλώττιση και σύνδεση κώδικα επίδειξης με βιβλιοθήκη\n");
    
    if (system("./lista") == 0)
        fprintf(stdout,"\nΕπιτυχής εκτέλεση προγράμματος της βιβλιοθήκης\n");

    return 0;
}