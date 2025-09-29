#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

typedef struct Nod Nod;
typedef struct Masina Masina;

struct Masina {
	int an;
	char* nume;
	float capacitate;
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

struct Nod {
	Masina masina;
	Nod* next;
};

void insertAtBeginning(Nod** start, Masina m)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->masina = m;
	nou->next = *start;
	*start = nou;
}

void printCar(Masina car)
{
	printf("%-5d %20s %6.2f c.c\n", car.an, car.nume, car.capacitate);
}

void printList(Nod* start)
{
	for (Nod* aux = start; aux != NULL; aux = aux->next)
		printCar(aux->masina);
}



void insertAtEnd(Nod** start, Masina car)
{
	if (*start)
	{
		Nod* aux = *start;
		while (aux->next)
		{
			aux = aux->next;
		}
		Nod* nou = malloc(sizeof(Nod));
		nou->masina = car;
		nou->next = NULL;
		aux->next = nou;

	}
	else
	{
		Nod* nou = malloc(sizeof(Nod));
		nou->masina = car;
		nou->next = *start;
		*start = nou;
	}
}

void readFILE(char* fileName, Nod** start)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertAtEnd(start, readMasina(f));
	fclose(f);
}


int main()
{
	Nod* start = NULL;
	readFILE("Masini.txt", &start);
	printList(start);

	return 0;
}
