#include "libLista.h"

void printlsem(Student *lista,int sem);
void printl(Student *lista);
void exactsem(Student *lista,Student **nealista,int sem);
void changeam(Student **lista,unsigned int oldam,unsigned int newam);
void changename(Student **lista,unsigned int am,char * newname);
void changesem(Student **lista,unsigned int am,int newsem);

int main()
{
    Student *lista = init();

    Student *new1 = (Student *)malloc(sizeof(Student));
    Student *new2 = (Student *)malloc(sizeof(Student));
    Student *new3 = (Student *)malloc(sizeof(Student));
    Student *new4 = (Student *)malloc(sizeof(Student));
    Student *new5 = (Student *)malloc(sizeof(Student));

    new1->AM = 34254;
    strcpy(new1->namesur,"Johan Liebert");
    new1->semester = 3;
    add(&lista,new1);

    new2->AM = 33564;
    strcpy(new2->namesur,"Annie Liebert");
    new2->semester = 3;
    add(&lista,new2);

    new3->AM = 12234;
    strcpy(new3->namesur,"Kenzou Tenma");
    new3->semester = 4;
    add(&lista,new3);

    new4->AM = 50843;
    strcpy(new4->namesur,"Heinrich Lunge");
    new4->semester = 5;
    add(&lista,new4);

    new5->AM = 72832;
    strcpy(new5->namesur,"Grimmer");
    new5->semester = 5;
    add(&lista,new5);

    printf("===ΕΚΤΎΠΩΣΗ ΛΊΣΤΑΣ===\n\n");
    printl(lista);
    printf("\n");

    printf("===ΈΛΕΓΧΟΣ SEARCH===\n\n");

    unsigned int am1 = 33564;
    unsigned int am2 = 24382;

    Student *Am = search(&lista,&am1,1);
    Student *Name = search(&lista,"Kenzou Tenma",2);
    Student *Error = search(&lista,&am2,1);

    if (Am != NULL)
        fprintf(stdout,"(Από SearchAM=33564)\nAM: %u, Name: %s\n",Am->AM,Am->namesur);
    if (Name != NULL)
        fprintf(stdout,"(Από SearchSur=Kenzou Tenma)\nAM: %u, Name: %s\n",Name->AM,Name->namesur);
    printf("\n");

    printf("===ΕΚΤΎΠΩΣΗ ΜΕ ΒΆΣΗ ΕΞΆΜΗΝΟ\n\n");
    printlsem(lista,3);
    printlsem(lista,6);
    printf("\n");

    printf("===ΝΕΑ ΛΙΣΤΑ ΜΕ ΒΑΣΗ ΕΞΆΜΗΝΟ===\n\n");
    Student *nealista = init();
    exactsem(lista,&nealista,5);
    printf("Για εξάμηνο 5\n");
    printl(nealista);
    printf("\n");
    
    printf("===ΑΦΑΙΡΕΣΗ ΤΟΥ ΦΟΙΤΗΤΉ HEINRICH LUNGE===\n\n");
    deleten(&lista,50843);
    printl(lista);
    printf("\n");

    printf("===ΑΛΛΑΓΉ ΑΜ ΤΟΥ KENZOU TENMA===\n\n");
    changeam(&lista,12234,88888);
    printf("(Από 12234 σε 88888)\n");
    printf("\n");

    printf("===ΑΛΛΑΓΉ ΑΜ ΓΙΑ ΛΆΘΟΣ===\n\n");
    changeam(&lista,88888,33564);
    printf("\n");

    printf("===ΑΛΛΑΓΉ ΟΝ/ΕΠ ΤΗΣ ANNIE LIEBERT===\n\n");
    changename(&lista,33564,"Nina Fortner");
    printf("(Από Annie Liebert σε Nina Fortner)\n");  
    printf("\n");

    printf("===ΑΛΛΑΓΉ ΕΞΑΜΉΝΟΥ ΤΟΥ JOHAN LIEBERT===\n\n");
    changesem(&lista,34254,9);
    printf("(Από 3 σε 9)\n");
    printl(lista);    
    printf("\n");

    printf("===ΔΙΑΓΡΑΦΗ ΌΛΩΝ ΤΩΝ ΚΌΜΒΩΝ===\n\n");
    massdel(&lista);
    printf("\n");

    printf("===ΕΠΑΝΑΤΟΠΟΘΈΤΗΣΗ ΦΟΙΤΗΤΩΝ ΣΤΗΝ ΛΊΣΤΑ ΓΙΑ ΈΛΕΓΧΟ===\n\n");
    Student *fortest1 = (Student *)malloc(sizeof(Student));
    Student *fortest2 = (Student *)malloc(sizeof(Student));

    fortest1->AM = 23809;
    strcpy(fortest1->namesur,"Dieter");
    fortest1->semester = 1;
    add(&lista,fortest1);

    fortest2->AM = 18237;
    strcpy(fortest2->namesur,"Martin Reest");
    fortest2->semester = 5;
    add(&lista,fortest2);

    printl(lista);

    return 0;
}

void printlsem(Student *lista,int sem)
{
    if (lista == NULL)
    {
        fprintf(stderr,"Άδεια Λίστα\n");
        return;
    }

    Student *temp = lista;
    int counter=0;

    while (temp != NULL)
    {
        if (sem == temp->semester)
        {
            fprintf(stdout,"AM: %u, Name: %s,Semester: %d\n",temp->AM,temp->namesur,temp->semester);
            counter++;
        }        
        temp = temp->next;
    }    

    if (counter == 0)
    {
        fprintf(stderr,"Δεν υπάρχει φοιτητής στο %d εξάμηνο\n",sem);
    }
}

void printl(Student *lista)
{
    if (lista == NULL)
    {
        fprintf(stderr,"Άδεια Λίστα\n");
        return;
    }
    
    Student *temp = lista;

    while (temp != NULL)
    {
        fprintf(stdout,"AM: %u, Name: %s,Semester: %d\n",temp->AM,temp->namesur,temp->semester);
        temp = temp->next;
    }
}

void exactsem(Student *lista,Student **nealista,int sem)
{
    Student *temp = lista;

    while (temp != NULL)
    {
        if (temp->semester == sem)
        {
            Student *copy = (Student *)malloc(sizeof(Student));
            copy->AM = temp->AM;
            strcpy(copy->namesur, temp->namesur);
            copy->semester = temp->semester;
            
            add(nealista, copy);
        }
        temp = temp->next;
    }
}

void changeam(Student **lista,unsigned int oldam,unsigned int newam)
{
    if (*lista == NULL)
    {
        fprintf(stderr,"Άδεια Λίστα\n");
        return;
    }    

    if (search(lista,&newam,1) != NULL)
    {
        fprintf(stderr,"Το ΑΜ %u που δόθηκε χρησιμοποιείται ήδη\n",newam);
        return;
    }

    Student *studold = search(lista,&oldam,1);
    if (studold == NULL)
    {
        return;
    }

    Student *studnew = (Student *)malloc(sizeof(Student));
    studnew->AM = newam;
    strcpy(studnew->namesur,studold->namesur);
    studnew->semester = studold->semester;

    deleten(lista,oldam);
    add(lista,studnew);
}

void changename(Student **lista,unsigned int am,char *newname)
{
    if (*lista == NULL)
    {
        fprintf(stderr,"Άδεια Λίστα\n");
        return;
    }    

    Student *temp = *lista;

    while (temp != NULL)
    {
        if (temp->AM == am)
        {
            strcpy(temp->namesur,newname);
        }
        temp = temp->next;
    }
}

void changesem(Student **lista,unsigned int am,int newsem)
{
    if (*lista == NULL)
    {
        fprintf(stderr,"Άδεια Λίστα\n");
        return;
    }    

    Student *temp = *lista;

    while (temp != NULL)
    {
        if (temp->AM == am)
        {
            temp->semester = newsem;
        }
        temp = temp->next;
    }
}