#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

typedef struct Nod Nod;
typedef struct Animal Animal;
typedef struct HashTable HT;

struct Animal {
	char* specie;
	int varsta;
	float greutate;

};

struct Nod {
	Animal animal;
	Nod* next;
};

struct HashTable {
	int dim;
	Nod** vector;
};

int hash(int dim, char* specie)
{
	int suma = 0;
	int j = 13;
	for (int i = 0; i < strlen(specie); i++)
		suma += specie[i] * 31 + (j++);
	return suma % dim;
}

HT initializareHT(int dim) {
	HT ht;
	ht.dim = dim;
	ht.vector = malloc(sizeof(Nod*) * dim);
	for (int i = 0; i < dim; i++)
		ht.vector[i] = NULL;
	return ht;
}

void insereazaNodInLista(Nod** start, Animal a)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->animal = a;
	nou->next = *start;
	*start = nou;
}

void insereazaInHashTable(HT ht, Animal a)
{
	int pozitie = hash(ht.dim, a.specie);
	insereazaNodInLista(&(ht.vector[pozitie]), a);
}

Animal citesteAnimal(FILE* f)
{
	char buffer[128];
	Animal a;
	char* data = NULL;
	fgets(buffer, 128, f);

	data = strtok(buffer, ",");
	a.specie = malloc(sizeof(char) * (strlen(data) + 1));
	strcpy(a.specie, data);

	data = strtok(NULL, ",");
	a.varsta = atoi(data);

	data = strtok(NULL, ",");
	a.greutate = atof(data);

	return a;

}

HT citesteFisier(char* numeF, int* nr)
{
	FILE* f;
	f = fopen(numeF, "r");
	if (!f) {
		printf("Fisierul nu a putut fi deschis!\n");
		exit(1);
	}
	else {
		printf("Fisierul a fost deschis cu succes.\n");
	}
	char buffer[128];
	fgets(buffer, 128, f);
	*nr = (int)strtol(buffer, NULL, 10);
	printf("Numar de animale citit: %d\n", *nr);
	HT ht = initializareHT(*nr);
	for (int i = 0; i < *nr; i++)
		insereazaInHashTable(ht, citesteAnimal(f));
	fclose(f);
	return ht;
}

void afiseazaAnimal(Animal a) {
	printf("Animalul %s are varsta de %d ani si greutatea de %6.2f kg.\n", a.specie, a.varsta, a.greutate);
}

void afiseazaLista(Nod* start)
{
	for (Nod* aux = start; aux != NULL; aux = aux->next)
	{
		printf("\t");
		afiseazaAnimal(aux->animal);
	}

}

void afiseazaHT(HT ht)
{
	for (int i = 0; i < ht.dim; i++)
	{
		printf("Vectorul %d :\n", i);
		afiseazaLista(ht.vector[i]);
	}
}




int main()
{
	int nr;
	HT ht=citesteFisier("animale.txt", &nr);
	afiseazaHT(ht);

	return 0;
}