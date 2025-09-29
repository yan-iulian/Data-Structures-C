#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

typedef struct Dllist Dllist;
typedef struct Masina Masina;
typedef struct Nod Nod;

struct Masina {
	int an;
	char* nume;
	float capacitate;
};

struct Nod {
	Masina car;
	Nod* next;
	Nod* prev;

};

Masina readMasina(FILE* f)
{
	char buffer[100];
	Masina car;
	fgets(buffer, 100, f);
	char* data = NULL;
	data = strtok(buffer, ",");
	car.an = atoi(data);
	data = strtok(NULL, ",");
	car.nume = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(car.nume, data);
	data = strtok(NULL, ",");
	car.capacitate = atof(data);

	return car;
}

struct Dllist{
	Nod* start;
	Nod* end;
};


void insertAtBeginning(Dllist* list, Masina car)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->car = car;
	nou->next = list->start;
	nou->prev = NULL;
	if (list->start)
	{
		list->start->prev = nou;
	}
	else
		list->end = nou;
	list->start = nou;
}


void insertAtEnd(Dllist* list, Masina m)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->car = m;
	nou->next = NULL;
	nou->prev = list->end;

	if (list->end)
		list->end->next = nou;
	else
		list->start = nou;
	list->end = nou;
}

void readFile(char* fileName, Dllist* list)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertAtBeginning(list, readMasina(f));
	fclose(f);
}

void printCar(Masina car)
{
	printf("%-5d %20s %6.2f c.c\n", car.an, car.nume, car.capacitate);
}

void printList(Dllist list)
{
	for (Nod* aux =list.start; aux != NULL; aux = aux->next)
		printCar(aux->car);
}


int main()
{
	Dllist list = { NULL,NULL };
	readFile("Masini.txt", &list);
	printList(list);
	return 0;
}
