#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

typedef struct CursaAeriana CA;

struct CursaAeriana {
	char* cod;
	char* destinatie;
	char* dataPlecare;
	char* oraPlecare;
	short int intarziere;//nr minute
};

typedef struct Nod Nod;
struct Nod
{
	CA ca;
	Nod* next;
};
typedef struct HashTable HT;

struct HashTable {
	int size;
	Nod** array;
};

int hash(int size, char* key)
{
	int suma = 0;
	for (int i = 0; i < strlen(key); i++)
		suma += key[i] * 31;
	return suma % size;
}

HT initializeazaHT(HT ht, int size)
{
	HT ht;
	ht.size = size;
	ht.array = malloc(sizeof(Nod*)*size);
	for (int i = 0; i < size; i++)
		ht.array[i] = NULL;
	return ht;
}

void insereazaLista(CA ca, Nod** start)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->ca = ca;
	nou->next = *start;
	*start = nou;
}

HT insereazaInHT(HT ht, CA ca)
{
	int position = hash(ht.size, ca.cod);
	insereazaLista(ca, &(ht.array[position]));
}

void printCa(CA ca)
{
	printf("%s , %s , %s , %s , %hd", ca.cod, ca.dataPlecare, ca.destinatie, ca.oraPlecare, ca.intarziere);
}

void printList(Nod* start)
{
	if (start != NULL)
	{
		while (start)
		{
			printCA(start->ca);
			start = start->next;
		}
	}
	else
		printf("Lista e goala!");
}

void printHashTable(HT ht)
{
	for (int i = 0; i < ht.size; i++)
	{
		printf("Lista %d: \n ", i);
		printList(ht.array[i]);
	}
}

CA searchInHashTable(HT ht, char* key)
{
	int position = hash(ht.size, key);
	Nod* aux = ht.array[position];
	while (aux && strcmp(aux->ca.cod, key))
	{
		aux = aux->next;
	}
	if (aux)
	{
		printf("Found at position %d: ", position);
		return aux->ca;
	}
	else
	{
		printf("\nNu s a gasit !");
		CA err = { NULL,NULL,NULL,NULL,0 };
		return err;
	}
}

void deleteCarBYDelays(Nod** start, CA ca, int *nr)
{
	*nr = 0;
	if (*start)
	{
		Nod* aux = *start;
		Nod* prev = NULL;
		while (aux)
		{
			if (ca.intarziere > 120)
			{
				if (prev)
				{
					Nod* to_be_deleted = aux;
					prev->next = aux->next;
					aux = aux->next;
					free(to_be_deleted->ca.cod);
					free(to_be_deleted->ca.dataPlecare);
					free(to_be_deleted->ca.destinatie);
					free(to_be_deleted->ca.intarziere);
					free(to_be_deleted->ca.oraPlecare);
					free(to_be_deleted);
					(*nr)++;
				}
				else
				{
					Nod* to_be_deleted = aux;
					aux = aux->next;
					*start = aux;
					free(to_be_deleted->ca.cod);
					free(to_be_deleted->ca.dataPlecare);
					free(to_be_deleted->ca.destinatie);
					free(to_be_deleted->ca.intarziere);
					free(to_be_deleted->ca.oraPlecare);
					free(to_be_deleted);
					(*nr)++;
				}
			}
			else
			{
				prev = aux;
				aux = aux->next;
			}
		}
	}
	else
	{
		printf("Lista e goala!");
	}
}


