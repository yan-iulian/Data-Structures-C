#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include "lista.h"

void adauga_la_inceput(Dllist* list, Car informatie)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->informatie = informatie;
	nou->next = list->start;
	nou->prev = NULL;

	if (list->start != NULL)
	{
		list->start->prev = nou;

	}
	else
	{
		list->end = nou;
	}

	
	list->start = nou;
}


void insertAtEnd(Dllist* list, Car informatie)
{
	// Aloc?m memorie pentru nodul nou
	Nod* nou = malloc(sizeof(Nod));
	if (nou == NULL) {
		// Dac? alocarea a e?uat, ie?im din func?ie
		printf("Eroare la alocarea memoriei pentru nodul nou!\n");
		return;
	}

	// Ini?ializ?m nodul nou
	nou->informatie = informatie;
	nou->next = NULL;
	nou->prev = list->end;

	// Dac? lista nu este goal?, conect?m nodul nou la final
	if (list->start != NULL)
	{
		// Lista nu este goal?, facem leg?tura cu nodul curent de la sfâr?it
		list->end->next = nou;
	}
	else
	{
		// Dac? lista este goal?, nodul nou devine atât startul, cât ?i sfâr?itul listei
		list->start = nou;
	}

	// Actualiz?m sfâr?itul listei
	list->end = nou;
}

Car sterge_de_la_inceput(Dllist* list)
{
	if (list->start != NULL)
	{
		Nod* va_fi_sters = list->start;
		Car deleted = va_fi_sters->informatie;
		if (list->start->next != NULL)
		{	
			list->start = list->start->next;
			list->start->prev = NULL;
			free(va_fi_sters);
		}
		else
		{
			list->start = NULL;
			list->end = NULL;
			free(va_fi_sters);

		}
		return deleted;
	}
	else
	{
		printf("\nLista este goala !");
		Car empty = { 0,"Empty",0.00 };
		return empty;
	}
}


Car sterge_de_la_sfarsit(Dllist* list)
{
	Nod* va_fi_sters = list->end;
	Car deleted = va_fi_sters->informatie;
	if (list->end != NULL)
	{
		if (list->end->prev != NULL)
		{
			list->end = list->end->prev;
			list->end->next = NULL;
			free(va_fi_sters);
		}
		else
		{
			list->end = NULL;
			list->start = NULL;
			free( va_fi_sters);
		}
		return deleted;
	}
	else
	{
		printf("\nLista este goala!");
		Car deleted = { 0,"Empty",0.00 };
		return deleted;
	}
	

}

void afiseaza_masina(Car c)
{
	printf("\n%s din anul %d are capacitatea cilindrica de %6.2f", c.an, c.marca, c.cc);
}



void afiseaza_de_la_inceput(Dllist list)
{
	if (list.start != NULL)
	{
		while (list.start != NULL)
		{
			afiseaza_masina(list.start->informatie);
			list.start = list.start->next;
		}
	}
	else printf("\nLista e goala!");

}

void afiseaza_de_la_sfarsit(Dllist list)
{
	if (list.end != NULL)
	{
		while (list.end != NULL)
		{
			afiseaza_masina(list.end->informatie);
			list.end = list.end->prev;
		}
	}
	else
	{
		printf("\nLista e goala!");
	}
}

//stergem din lista toate masinile care au anul de fabricatie mai mic decat parametrul an
void stergere(Dllist* list, int an)
{
	if (list->start != NULL)
	{
		Nod* curent = list->start;
		while (curent != NULL)
		{
			if (curent->informatie.an < an)
			{
				Nod* va_fi_sters = curent;
				curent = curent->next;
				if (va_fi_sters == list->start)
					list->start = va_fi_sters->next;
				if (va_fi_sters == list->end)
					list->end = va_fi_sters->prev;
				if (va_fi_sters->prev != NULL) {
					va_fi_sters->prev->next = va_fi_sters->next;
				}
				if (va_fi_sters->next != NULL) {
					va_fi_sters->next->prev = va_fi_sters->prev;
				}
				if (list->start == NULL)
					list->end = NULL;
				free(va_fi_sters->informatie.marca);
				free(va_fi_sters);
			}
			else
			{
				curent = curent->next;
			}
		}

	}
	else
	{
		printf("\nLista e goala !");
	}
}


// stergem din lista toate masinile care au anul de fabricatie mai mic decat parametrul an
//void stergere2(Dllist * list, int an)
//{
//	if (list->start != NULL)
//	{
//		Nod* curent = list->start;
//		while (curent != NULL)
//		{
//			if (curent->informatie.an < an)
//			{
//				if (curent->prev != NULL)
//				{
//					Nod* va_fi_sters = curent;
//					curent->prev->next = curent->next;
//					curent->next->prev = curent->prev;
//					curent = curent->next;
//					free(va_fi_sters->informatie.marca);
//					free(va_fi_sters);
//
//				}
//				else
//				{
//					Nod* va_fi_sters = curent;
//					curent->next->prev = NULL;
//					curent = curent->next;
//					free(va_fi_sters->informatie.marca);
//					freef(va_fi_sters);
//
//				}
//			}
//			else
//			{
//				curent = curent->next;
//			}
//		}
//
//	}
//	else
//	{
//		printf("\nLista e goala !");
//	}
//}