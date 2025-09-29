#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <stdlib.h>

typedef struct Car Car;
typedef struct Nod Nod;
typedef struct HashTable HT;


struct Car {
	int an;
	char* marca;
	float cc;

};

struct Nod {
	Car info;
	Nod* next;
};

struct HashTable {
	int dim;
	Nod** vector;
};




Car citire_masina_din_fisier(FILE* f)
{
	char buffer[50];
	Car car;
	fgets(buffer, 50, f);
	char* data;
	data = strtok(buffer, ",");
	car.an = atoi(data);
	data = strtok(NULL, ",");
	car.marca = malloc(sizeof(char) * (1 + strlen(data)));
	strcpy(car.marca, data);
	data = strtok(NULL, ",");
	car.cc = atof(data);
	//printf("%d %s %5.2f", car.an,car.marca,car.cc) ;
	return car;

}

void citire_fisier(char* fileName, int* nr) {

	FILE* f = fopen(fileName, "r");
	while (!feof(f))
	{
		citire_masina_din_fisier(f);
		(*nr)++;
	}
	fclose(f);
}

int hash(int size, char* cheie)
{
	int sum = 0;
	for (int i = 0; i < strlen(cheie); i++)
		sum += cheie[i];	
	return sum % size;
}

HT initializare_hashTable(int size)
{
	HT ht;
	ht.dim = size;
	ht.vector = malloc(sizeof(Nod*) * size);
	for (int i = 0; i < size; i++)
		ht.vector[i] = NULL;
		return ht;
}

void insereaza_lista(Nod** start, Car car)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->info = car;
	nou->next = NULL;
	if (*start)
	{
		nou->next = *start;
		*start = nou;
	}
	else
	{
		*start = nou;
	}
}

void hashTableInsert(HT hashtable, Car car)
{
	//determin o pozitie
	int position = hash(hashtable.dim, car.marca);
	insereaza_lista(&(hashtable.vector[position]), car);

}



int main()
{
	

	return 0;
}
