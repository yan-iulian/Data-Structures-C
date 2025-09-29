#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "masini.h"

extern void adauga_la_inceput(Nod** start, Car informatie);
extern void adauga_la_sfarsit(Nod** start, Car informatie);
extern void sterge_de_la_inceput(Nod** start);
extern void afiseaza_lista(Nod* start);
extern Car sterge_masina_de_la_inceput(Nod** start);
extern Car sterge_masina_de_la_sfarsit(Nod** start);
extern void stergere_dupa_an(Nod** start, int an);
extern void sterge_dupa_marca(Nod** start, const char* _marca);





void adauga_la_inceput(Nod** start, Car informatie)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->informatie = informatie;
	nou->next = start;
	*start = nou;
}

void adauga_la_sfarsit(Nod** start, Car informatie)
{
	Nod* nou = malloc(sizeof(Car));
	nou->informatie = informatie;
	nou->next = NULL;
	
	if (start != NULL)
	{
		Nod* aux = start;
		while (aux->next != NULL)
			aux->next = aux;
		aux->next = nou;
	}
	else
	{
		*start = nou;
	}

}

void sterge_de_la_inceput(Nod** start)
{
	if (*start != NULL)
	{
		Nod* aux = *start;
		Car car = aux->informatie;
		printf("Am sters primul nod care continea :");
		afiseazaMasina(car);
		*start = (*start)->next;
		free(aux);
	}
	else printf("Lista e deja goala!");
}

void afiseaza_lista(Nod* start)
{
	while (start != NULL)
	{
		afiseazaMasina(start->informatie);
		start = start->next;
	}

}

Car sterge_masina_de_la_inceput(Nod** start)
{
	if(*start!=NULL)
	{
		Nod* aux = *start;
		*start = (*start)->next;
		Car stearsa = aux->informatie;
		free(aux);
		return stearsa;
	}
	else
	{
		printf("Masina nu a putut fi stearsa, lista e deja goala!");
		Car emptyCar = { 0,NULL,0 };
		return emptyCar;
	}
}

Car sterge_masina_de_la_sfarsit(Nod** start)
{
	if (*start == NULL)
	{
		printf("Lista e goala ,nu se pot face stergeri!");
		Car stearsa = { 0,NULL,0 };
		return stearsa;
	}
	else if((*start)->next==NULL)
	{
		Nod* aux = *start;
		*start = NULL;
		Car stearsa = aux->informatie;
		free(aux);
		return stearsa;
	}
	else
	{
		Nod* aux1 = *start;
		while (aux1->next->next != NULL)
		{
			aux1 = aux1->next;
		}
		Nod* aux2 = aux1->next;
		aux1->next = NULL;
		Car stearsa = aux2->informatie;
		free(aux2);
		return stearsa;


	}
}

void stergere_dupa_an(Nod** start, int an)
{
	if (*start != NULL)
	{
		Nod* inapoi = NULL;
		Nod* curent = *start;

		while (curent != NULL)
		{
			if (curent->informatie.an < 2018)
			{
				if (inapoi != NULL)
				{
					Nod* to_be_deleted = curent;
					inapoi->next = curent->next;
					curent = curent->next;
					free(to_be_deleted);
				}
				else
				{
					Nod* to_be_deleted = curent;

					curent = curent->next;
					*start = curent;
					free(to_be_deleted);
				}
			}
			else
			{
				inapoi = curent;
				curent = curent->next;

			}
		}
	}
	else printf("\nLista e goala !");
}

void sterge_dupa_marca(Nod** start,const char* _marca)
{
	if (*start != NULL)
	{
		Nod* curent = *start;
		Nod* inapoi = NULL;
		while (curent != NULL) {
			if (strcmp(curent->informatie.marca, _marca) == 0)
			{
				if (inapoi != NULL)
				{
					Nod* va_fi_sters = curent;
					inapoi->next = curent->next;
					curent = curent->next;
					free(va_fi_sters->informatie.marca);
					free(va_fi_sters);
				}
				else
				{
					Nod* va_fi_sters = curent;
					curent = curent->next;
					*start = curent;
					free(va_fi_sters->informatie.marca);
					free(va_fi_sters);
				}
			}
			else
			{
				inapoi = curent;
				curent = curent->next;
			}

		}


	}
	else printf("\nLista e goala, nu exista stergere!");
}



