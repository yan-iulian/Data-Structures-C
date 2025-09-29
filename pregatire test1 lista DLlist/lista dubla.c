#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student Stud;
struct Student {
	char* nume;
	int grupa;
	float medie;
};

typedef struct Nod Nod;
struct Nod {
	Stud stud;
	Nod* next;
	Nod* prev;
};

typedef struct DLlist Dllist;
struct DLlist {
	Nod* start;
	Nod* end;
};

void insereaza_la_inceput(Dllist* list, Stud stud) {
	Nod* nou = malloc(sizeof(Nod));

	nou->next = list->start;
	nou->prev = NULL;
	if (list->start)
	{
		list->start->prev = nou;
	}
	else
	{
		list->end = nou;
	}
	list->start = nou;
}

void insereaza_la_sfarsit(Dllist* list, Stud stud)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->stud = stud;
	nou->next = NULL;
	nou->prev = list->end;

	if (list->end)
	{
		list->end->next = nou;
	}
	else
	{
		list->start = nou;
	}
	list->end = nou;
}


Stud sterge_de_la_inceput(Dllist* list)
{
	if (list->start)
	{
		Nod* to_be_deleted = list->start;
		Stud sters = to_be_deleted->stud;
		if (list->start->next)
		{
			list->start = list->start->next;
			list->start->prev = NULL;
		}
		else
		{
			list->start = NULL;
			list->end = NULL;
		}
		free(to_be_deleted->stud.nume);
		free(to_be_deleted);
		return sters;

	}
	else
	{
		printf("Lista e goala!");
		Stud err = { "NULL",0,0 };
		return err;
	}
}


Stud stergere_de_la_sfarsit(Dllist* list)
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
			list->start = NULL;
			list->end = NULL;
		}
		free(to_be_deleted->stud.nume);
		free(to_be_deleted);
		return sters;
	}
	else
	{
		printf("Lista e goala!");
		Stud err = { "NULL",0,0 };
		return err;
	}
}

Stud citeste_student(char* buffer) {
	Stud stud;
	char* data = NULL;

	// Citim numele
	data = strtok(buffer, ",");
	stud.nume = malloc(sizeof(char) * (strlen(data) + 1)); // Alocăm memorie pentru nume
	strcpy(stud.nume, data);

	// Citim grupa
	data = strtok(NULL, ",");
	stud.grupa = atoi(data);

	// Citim media
	data = strtok(NULL, ",");
	stud.medie = atof(data);

	return stud;
}

void citesteFisier(Dllist* list, int* nr, const char* numeF) {
	FILE* f = fopen(numeF, "r");
	if (!f) {
		printf("Eroare la deschiderea fisierului.\n");
		return;
	}

	char buffer[128];
	while (fgets(buffer, 128, f)) {
		// Eliminăm caracterul de newline din sfârșitul liniei
		buffer[strcspn(buffer, "\n")] = 0;

		// Citim studentul și îl inserăm în listă
		Stud stud = citeste_student(buffer);
		insereaza_la_inceput(list, stud);
		(*nr)++;
	}

	fclose(f);
}



void afiseazaStudent(Stud stud)
{
	printf("\n%s din grupa %d are media %5.2f .", stud.nume, stud.grupa, stud.medie);
}

void afiseazaLista(Dllist list)
{
	if (list.start)
	{
		Nod* p = list.start;  // pointer temporar pentru a nu modifica list.start
		while (p)  // folosim p, nu list.start
		{
			afiseazaStudent(p->stud);
			p = p->next;  // continuăm parcurgerea cu pointerul temporar
		}
	}
	else
	{
		printf("Lista e goala!\n");
	}
}




int main()
{

	Dllist list;
	list.start = NULL;
	list.end = NULL;
	int nr = 0;
	citesteFisier("studenti.txt", &nr, &list);

	afiseazaLista(list);

	return 0;
}