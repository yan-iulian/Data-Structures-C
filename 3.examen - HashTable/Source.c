#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

typedef struct Masina Masina;
typedef struct Nod Nod;
typedef struct HashTable HT;

struct Masina {
	int an;
	char* nume;
	float capacitate;
};

struct Nod {
	Masina car;
	Nod* next;

};

struct HashTable {
	int dim;
	Nod** vector;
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

HT initHT(int dim)
{
	HT ht;
	ht.dim = dim;
	ht.vector = malloc(ht.dim * sizeof(Nod*));

	for (int i = 0; i < ht.dim; i++)
		ht.vector[i] = NULL;

	return ht;

}

int hashF(int hashTableDim,char* nume)
{
	int suma = 0;
	for (int i = 0; i < strlen(nume); i++)
		suma += nume[i] + 13;
	return suma % hashTableDim;
}

void insertAtEnd(Nod** start, Masina m)
{
	if (*start)
	{
		Nod* aux = *start;
		while (aux->next)
			aux = aux->next;
		Nod* nou = malloc(sizeof(Nod));
		nou->car = m;
		nou->next = NULL;
		aux->next = nou;
	}
	else
	{
		Nod* nou = malloc(sizeof(Nod));
		nou->car = m;
		nou->next = *start;
		*start = nou;
	}
}

void printCar(Masina m)
{
	printf("%4d %20s %-5.2f\n", m.an, m.nume, m.capacitate);
}

void printList(Nod* start)
{
	for (Nod* aux = start; aux != NULL; aux = aux->next)
		printCar(aux->car);
}

void insertInHash(HT ht, Masina m)
{
	int position = hashF(ht.dim, m.nume);
	insertAtEnd(&ht.vector[position], m);
}



void printHash(HT ht)
{
	for (int i = 0; i < ht.dim; i++)
	{
		printf("\n");
		printf("\t\tVector %d\n", i + 1);
		printList(ht.vector[i]);
		
	}
}

void readFile(char* fileName, HT ht)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertInHash(ht, readMasina(f));
	fclose(f);
}

int main()
{
	HT ht = initHT(13);
	readFile("Masini.txt", ht);
	printHash(ht);
	
}