#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>


typedef struct Nod Nod;
typedef struct HashTable HT;
typedef struct Student Stud;
struct Student {
	char* nume;
	int grupa;
	float medie;
};
struct Nod {
	Stud stud;
	Nod* next;
};
struct HashTable {
	int dim;
	Nod** vector;
};


int hash(int dim, char* key) {
	int suma = 0;
	int j = 0;
	for (int i = 0; i < strlen(key); i++)
		suma += 31 * key[i] + (j++);
	return suma % dim;
}

HT initializareHashTable(int dim)
{
	HT ht;
	ht.dim = dim;
	ht.vector = malloc(sizeof(Nod*) * dim);
	for (int i = 0; i < dim; i++)
		ht.vector[i] = NULL;
	return ht;
}

void insereazaInLista(Nod** start, Stud stud)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->stud = stud;
	nou->next = *start;
	*start = nou;
}

void insereazaInLista2(Nod** start, Stud stud)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->stud = stud;
	nou->next = NULL;
	if (*start)
	{
		Nod* aux = *start;
		while (aux->next)
			aux = aux->next;
		aux->next = nou;
	}
	else
	{
		*start = nou;
	}
}

void introducereInHT(HT ht, Stud stud)
{
	int positie = hash(ht.dim, stud.nume);
	insereazaInLista(&(ht.vector[positie]), stud);
}

Stud citesteStudent(FILE* f)
{
	char buffer[128];
	Stud stud;
	char* data = NULL;
	fgets(buffer, 128, f);

	data = strtok(buffer, ",");
	stud.nume = malloc(sizeof(char) * (strlen(data) + 1));
	strcpy(stud.nume, data);
	
	data=strtok(NULL,",");
	stud.grupa = atoi(data);

	data = strtok(NULL, ",");
	stud.medie = atof(data);

	return stud;
}

HT citesteFisier(char* numeF, int* nr) {
	FILE* f = fopen(numeF, "r");
	
	char buffer[50];
	fgets(buffer, 50, f);
	*nr = atoi(buffer);
	
	HT ht = initializareHashTable(*nr);

	for (int i = 0; i < *nr; i += 1)
	{
		introducereInHT(ht, citesteStudent(f));
	}
	return ht;
}

void afiseazaStudent(Stud stud)
{
	printf("%s de la grupa %d are media %5.2f\n", stud.nume, stud.grupa, stud.medie);
}

void afiseazaLista(Nod* start)
{
	for (Nod* aux = start; aux != NULL; aux = aux->next)
	{
		printf("\t");
		afiseazaStudent(aux->stud);
	}
}

void afiseazaHT(HT ht)
{
	for (int i = 0; i < ht.dim; i++)
	{
		printf("Vector %d :\n",i);
		afiseazaLista(ht.vector[i]);
	}
}


Stud searchInHashTable(HT ht, char* nume)
{
	int position = hash(ht.dim, nume);
	Nod* aux = ht.vector[position];
	
	while (aux && strcmp(aux->stud.nume, nume))
		aux = aux->next;
	if (aux)
	{
		printf("\nS a gasit la pozitia %d!\n", position);
		return aux->stud;
	}
	else
	{
		printf("Nu s a gasit!");
		Stud err = { "NULL",0,0.0 }; 
		return err;
	}

}

void sterge_din_lista(Nod** start, float medie)
{
	Nod* aux = *start;
	Nod* prev = NULL;

	while (aux)
	{
		Nod* next = aux->next;

		if (aux->stud.medie < medie)
		{
			if (prev)
			{
				prev->next = aux->next;
			}
			else
			{
				*start = aux->next;
			}

			free(aux);
		
		}
		else
		{
			prev = aux;
		}

		aux = next;
	}
}

int numaraStudentiDinGrupa(HT ht,int grupa)
{
	int nr = 0;
	for (int i = 0; i < ht.dim; i++)
		for (Nod* aux=ht.vector[i]; aux != NULL; aux = aux->next)
			if (aux->stud.grupa == grupa)
				nr++;
	return nr;
}

void sterge_studenti_cu_medie_sub_5(HT ht)
{
	for (int i = 0; i < ht.dim; i++)
	{
		sterge_din_lista(&ht.vector[i], 5);
	}
	printf("\nStergerea a avut loc cu succes!");
}


int main()
{
	int nr = 0;
	HT ht = citesteFisier("studenti.txt", &nr);
	afiseazaHT(ht);

	Stud stud=searchInHashTable(ht, "Iulian");
	afiseazaStudent(stud);

	int nr2 = numaraStudentiDinGrupa(ht, 1061);
	printf("\n%d", nr2);

	sterge_studenti_cu_medie_sub_5(ht);
	printf("\n\n");
	afiseazaHT(ht);


	return 0;
}