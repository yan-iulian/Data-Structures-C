#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structura pentru student
typedef struct Student Stud;
struct Student {
    char* nume;
    int grupa;
    float medie;
};

// Structura pentru nodul listei dublu înl?n?uite
typedef struct Nod Nod;
struct Nod {
    Stud stud;
    Nod* next;
    Nod* prev;
};

// Structura pentru lista dublu înl?n?uit?
typedef struct DLlist Dllist;
struct DLlist {
    Nod* start;
    Nod* end;
};

// Func?ia de inserare la începutul listei
void insereaza_la_inceput(Dllist* list, Stud stud) {
    Nod* nou = malloc(sizeof(Nod));
    if (!nou) {
        printf("Eroare la alocarea memoriei!\n");
        return;
    }

    nou->stud = stud;
    nou->next = list->start;
    nou->prev = NULL;
    if (list->start) {
        list->start->prev = nou;
    }
    else {
        list->end = nou;
    }
    list->start = nou;
}

// Func?ia de citire a unui student dintr-o linie
Stud citeste_student(char* buffer) {
    Stud stud;
    char* data = NULL;

    // Citim numele
    data = strtok(buffer, ",");
    stud.nume = malloc(sizeof(char) * (strlen(data) + 1)); // Aloc?m memorie pentru nume
    strcpy(stud.nume, data);

    // Citim grupa
    data = strtok(NULL, ",");
    stud.grupa = atoi(data);

    // Citim media
    data = strtok(NULL, ",");
    stud.medie = atof(data);

    return stud;
}



Stud sterge_de_la_sfarsit(Dllist* list)
{
    if (list->end)
    {
        Nod* to_be_deleted = list->end;
        Stud sters = to_be_deleted->stud;
        if (list->end->prev)
        {
            list->end = list->end->prev;
            list->end->next = NULL;
        }
        else
        {
            list->end = NULL;
            list->start = NULL;
        }
        //free(to_be_deleted->stud.nume);
        free(to_be_deleted);
        return sters;

    }
    else
    {
        printf("Lista e goala!");
        Stud sters = { "NULL",0,0.0 };
        return sters;
    }
}

// Func?ia de citire a fi?ierului
void citesteFisier(Dllist* list, int* nr, const char* numeF) {
    FILE* f = fopen(numeF, "r");
    if (!f) {
        printf("Eroare la deschiderea fisierului: %s\n", numeF);
        return;
    }

    char buffer[128];
    while (fgets(buffer, sizeof(buffer), f)) {
        // Elimin?m caracterul de newline din sfâr?itul liniei
        buffer[strcspn(buffer, "\n")] = 0;

        // Citim studentul ?i îl inser?m în list?
        Stud stud = citeste_student(buffer);
        insereaza_la_inceput(list, stud);
        (*nr)++;
    }

    fclose(f);
}

// Func?ia de afi?are a unui student
void afiseazaStudent(Stud stud) {
    printf("\n%s din grupa %d are media %5.2f .", stud.nume, stud.grupa, stud.medie);
}

// Func?ia de afi?are a listei de studen?i
void afiseazaLista(Dllist list) {
    if (list.start) {
        Nod* p = list.start;  // pointer temporar pentru a nu modifica list.start
        while (p) {  // folosim p, nu list.start
            afiseazaStudent(p->stud);
            p = p->next;  // continu?m parcurgerea cu pointerul temporar
        }
    }
    else {
        printf("Lista este goala!\n");
    }
}


int f1(Dllist list)
{
    int nr = 0;
    if (list.start)
    {
        while (list.start)
        {
            if (list.start->stud.medie > 8)
                nr++;
            list.start = list.start->next;
        }
        return nr;
    }
    else
    {
        printf("Lista e goala!");
        nr = -1;
        return nr;
    }
}

void stergere_elemente_lista(Dllist* list,float medie)
{
    if (list->start)
    {
        Nod* to_be_deleted = list->start;
        while (to_be_deleted)
        {
            Nod* next = to_be_deleted->next;
            if (to_be_deleted->stud.medie < medie)
            {
                if (to_be_deleted->prev)
                {
                    to_be_deleted->prev->next = to_be_deleted->next;
                }
                else
                {
                    list->start = to_be_deleted->next;
                }
                if (to_be_deleted->next)
                {
                    to_be_deleted->next->prev = to_be_deleted->prev;
                }
                else
                {
                    list->end = to_be_deleted->prev;
                }
                free(to_be_deleted->stud.nume);
                free(to_be_deleted);
            }
            to_be_deleted= next;
        }
    }
    else
    {
        printf("\nLista e goala!");
    }
}

void stergere_elemente_lista2(Dllist* list)
{
    if (list->start)
    {
        Nod* to_be_deleted = list->start;
        while (to_be_deleted)
        {
            Nod* next = to_be_deleted->next;
            if (to_be_deleted->stud.grupa != 1061)
            {
                if (to_be_deleted->prev)
                {
                    to_be_deleted->prev->next = to_be_deleted->next;

                }
                else
                {
                    list->start = to_be_deleted->next;
                }
                if (to_be_deleted->next)
                {
                    to_be_deleted->next->prev = to_be_deleted->prev;
                }
                else
                {
                    list->end = list->end->prev;
                }
                free(to_be_deleted->stud.nume);
                free(to_be_deleted);
            }
            to_be_deleted = next;
            
        }
        
    }
    else
    {
        printf("\nLista e goala!");
    }
}


int numara_studenti_din_1061(Dllist list)
{
    int nr = 0;
    for (Nod* aux = list.start; aux != NULL; aux = aux->next)
    {
        if (aux->stud.grupa == 1061)
            nr++;
    }
    return nr;
}

void scrie_in_vector2(Dllist list, Stud** vector)
{
    int nr = numara_studenti_din_1061(list);
    *vector = malloc(sizeof(Stud) * nr);
    int i = 0;
    for (Nod* aux = list.start; aux != NULL; aux = aux->next)
        if (aux->stud.grupa == 1061)
            (*vector)[i++] = aux->stud;

}


void scriere_in_vector(Dllist list, Stud** vector)
{
    int nr = f1(list);
    *vector = malloc(sizeof(Stud) * nr);
    int i = 0;
    for (Nod* aux = list.start; aux != NULL; aux = aux->next)
    {
        if (aux->stud.medie > 8)
        {
            (*vector)[i++] = aux->stud;
        }
    }
}




// Func?ia principal?
int main() {
    Dllist list;
    list.start = NULL;
    list.end = NULL;
    int nr = 0;

    // Citirea fi?ierului
    citesteFisier(&list, &nr, "studenti.txt");

    // Afi?area listei de studen?i
    afiseazaLista(list);


   /* printf("\n-------------");
    Stud stud = sterge_de_la_sfarsit(&list);
    printf("S a sters studentul: \n");
    afiseazaStudent(stud);
    printf("\nLista este:\n");
    afiseazaLista(list);*/

    /*printf("\n\n\nNr studentilor cu media mai mare de 8 este: ");
    int nr2 = f1(list);
    printf("%d", nr2);*/

  /*  printf("\n\n\nLista dupa modificare: \n");
    stergere_elemente_lista2(&list);
    afiseazaLista(list);*/

    printf("\n\n\nLista dupa modificare: \n");


    Stud* vector = NULL;
    scrie_in_vector2(list, &vector);
    for (int i = 0; i < numara_studenti_din_1061(list); i++)
    {
        afiseazaStudent(vector[i]);
    }



    return 0;
}
