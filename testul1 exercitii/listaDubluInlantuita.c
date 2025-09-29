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
	Nod* prev;
};

typedef struct DLlist Dllist;

struct DLlist {
	Nod* start;
	Nod* end;
};

CA citire_ca(FILE* f)
{
	CA ca;
	char buffer[128];
	fgets(buffer, 128, f);
	char* caData;

	caData = strtok(buffer, ",");
	ca.cod = malloc(sizeof(char) * (1 + strlen(caData)));
	strcpy(ca.cod, caData);

	caData = strtok(NULL, ",");
	ca.destinatie = malloc(sizeof(char) * (1 + strlen(caData)));
	strcpy(ca.destinatie, caData);

	caData = strtok(NULL, ",");
	ca.dataPlecare = malloc(sizeof(char) * (1 + strlen(caData)));
	strcpy(ca.dataPlecare, caData);

	caData = strtok(NULL, ",");
	ca.oraPlecare = malloc(sizeof(char) * (1 + strlen(caData)));
	strcpy(ca.oraPlecare, caData);

	caData = strtok(NULL, ",");
	ca.intarziere = atoi(caData);

	return ca;

}



void insert_at_start(Dllist* list, CA ca)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->ca = ca;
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

void citire_fisier(Dllist* list, int* nr, char* numeFisier)
{
	FILE* f = fopen(numeFisier, "r");
	if (!f)
		printf("Deschiderea nu a reusit!");
	else
	{
		*nr = 0;
		while (!feof(f))
		{
			insert_at_start(&list, citire_ca(f));
				(*nr)++;
		}
		fclose(f);

	}
}

//determinati cate curse din lista au un numar mai mare de 10 minute intarziere
short int f1(Dllist* list)
{
	short int nr = 0;
	if (list->start)
	{
		Nod* aux = list->start;
		while (aux)
		{
			if (aux->ca.intarziere > 10)
				nr++;
			aux = aux->next;
		}
		return nr;
	}
	else
	{
		printf("Lista e goala!");
		return -1;
	}
}

//functie care sterge toate cursele din lista care au mai mult de 120 minute intarziere
void f2(Dllist* list)
{
	if (list->start)
	{
		Nod* aux = list->start;
		while (aux)
		{
			if (aux->ca.intarziere > 120)
			{
				Nod* to_be_deleted = aux;
				if (to_be_deleted == list->start)
					list->start = list->start->next;
				else if (to_be_deleted == list->end)
					list->end = list->end->prev;
				else 
				{
					to_be_deleted->prev->next = aux->next;
					aux->next->prev = to_be_deleted->prev;
				}
				free(to_be_deleted->ca.cod);
				free(to_be_deleted->ca.dataPlecare);
				free(to_be_deleted->ca.destinatie);
				free(to_be_deleted->ca.intarziere);
				free(to_be_deleted->ca.oraPlecare);
				free(to_be_deleted);
				
			}
			aux = aux->next;
		}
	}
	else
		printf("Lista e goala!");
}

//functie care salveaza intr un VECTOR toate cursele aeriene care au avut intarzieri mai mari de 10 minute
void f3(CA*** vector, Dllist* list)
{
	**vector = malloc(sizeof(CA*) * f1(&list));
	
	if (list->start)
	{
		Nod* aux = list->start;
		int i = 0;
		while (aux)
		{
			if (aux->ca.intarziere > 10)
				*vector[i++] = aux;
			aux = aux->next;
		}
	}
	else
		printf("Lista e goala!");
}

int main()
{


	return 0;
}