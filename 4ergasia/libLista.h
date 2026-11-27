#ifndef LIBLISTA_H_
#define LIBLISTA_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student
{
    unsigned int AM;
    char namesur[30];
    int semester;
    struct Student *previous;
    struct Student *next;
} Student;

Student *init();
void add(Student **lista, Student *news);
Student * search(Student **lista,void *depends,int type);
void deleten(Student **lista,unsigned int AM);
Student * reachtop(Student *lista);
void massdel (Student **lista);

#endif