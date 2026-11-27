#include "libLista.h"

Student *init()
{
    return NULL;
}

void add(Student **lista, Student *news)
{
    news->previous = NULL;
    news->next = NULL;

    if (*lista == NULL)
    {
        *lista = news;
        return;
    }

    Student *temp = *lista;
    while (temp != NULL)
    {
        if (temp->AM < news->AM)
        {
            if (temp->next==NULL)
            {
                temp->next = news;
                news->previous = temp;
                news->next = NULL;
                return;
            }
            temp = temp->next;
        }
        else if (temp->AM == news->AM)
        {
            free(news);
            return;
        }
        else
        {
            news->previous = temp->previous;
            news->next = temp;
            if (temp->previous != NULL)
            {
                (temp->previous)->next = news;
            }
            else
            {
                *lista = news;
            }
            temp->previous = news;
            return;
        }
    }
}

Student * search(Student **lista,void *depends,int type)
{
    if (*lista == NULL)
    {
        fprintf(stderr,"Άδεια Λίστα\nx`");
        return NULL;
    }
    Student *temp = *lista;

    while (temp != NULL)
    {
        if (type == 1)
        {
            if (temp->AM == *(unsigned int *)depends)
            {
                return temp;
            }
            else if (temp->AM > *(unsigned int *)depends)
            {
                fprintf(stderr,"Δεν υπάρχει ο μαθητής με AM: %u\n",*(unsigned int *)depends);
                return NULL;
            }
            else
            {
                temp = temp->next;
            }
        }
        else if (type == 2)
        {
            if ((strcmp((char *)depends,temp->namesur)) == 0)
            {
                return temp;
            }
            else
            {
                temp = temp->next;
            }
        }
    }

    if (type == 1)
        fprintf(stderr,"Δεν υπάρχει ο μαθητής με AM: %u\n",*(unsigned int *)depends);
    else if(type == 2)
        fprintf(stderr,"Δεν υπάρχει ο μαθητής με Ονοματεπώνυμο: %s\n",(char *)depends);

    return NULL;
}

void deleten(Student **lista,unsigned int am)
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
            if (temp->previous != NULL)
                (temp->previous)->next = temp->next;
            else
                *lista = temp->next;
            if (temp->next != NULL)
                (temp->next)->previous = temp->previous;
            free(temp);
            return;
        }
        temp = temp->next;
    }
}

Student * reachtop(Student *lista)
{
    if (lista == NULL)
        return NULL;

    Student *temp = lista;

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    return temp;
}

void massdel (Student **lista)
{
    Student *top = reachtop(*lista);
    Student *temp;

    while(top != NULL)
    {
        temp = top;
        top = top->previous;
        free(temp);
    }

    *lista = NULL;
}