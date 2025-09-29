#include <stdio.h>
#include <malloc.h>
#include <string.h>


typedef struct Persoana Persoana;
struct Persoana {
	int nume;
	int varsta;

};

typedef struct Nod Nod;

struct Nod {
	Persoana persoana;
	Nod* next;
};



void adauga_la_inceput(Nod** start, Persoana persoana)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->persoana = persoana;
	nou->next = *start;
	*start = nou;
}

void adauga_la_sfarsit(Nod** start, Persoana persoana)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->persoana = persoana;
	nou->next = NULL;
	
	if (*start != NULL)
	{
		
		Nod* aux = *start;
		while (aux->next != NULL)
			aux = aux->next;
		aux->next = nou;	
	}
	else
	{
		*start = nou;
	}
}

void afiseaza(Persoana persoana)
{
	printf("\n%d are %d ani! ", persoana.nume,persoana.varsta);

}

Persoana sterge_inceput(Nod** start)
{
	Nod* sters = *start;
	*start = (*start)->next;
	Persoana stearsa = sters->persoana;
	free(sters);
	return stearsa;

}

Persoana sterge_sfarsit(Nod** start)
{
	if (*start != NULL)
	{
		Nod* aux = *start;
		while (aux->next->next != NULL)
			aux = aux->next;
		Nod* sters = aux->next;
		Persoana persoana = sters->persoana;
		free(sters);
		aux->next = NULL;
		return persoana;
	}
	else
	{
		Persoana persoana = { .nume = 0,.varsta = 0 };
		return persoana;
	}
	 
}

void afiseaza_lista(Nod* start)
{
	while (start != NULL)
	{
		afiseaza(start->persoana);
		start = start->next;
	}
}

int main()
{
	Nod* lista = NULL;

	Persoana persoana1 = { 1,10};
	Persoana persoana2 = { 2,12 };
	Persoana persoana3 = { 3,20 };
	Persoana persoana4 = { 4,23 };
	Persoana persoana5 = { 5,24 };

	adauga_la_inceput(&lista, persoana1);
	adauga_la_inceput(&lista, persoana2);
	adauga_la_sfarsit(&lista, persoana5);
	adauga_la_sfarsit(&lista, persoana1);

	while (lista != NULL)
	{
		afiseaza(lista->persoana);
		lista = lista->next;
	}

	afiseaza_lista(lista);


	return 0;

}
