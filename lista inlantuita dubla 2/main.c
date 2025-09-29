#include <stdio.h>
#include <malloc.h>

typedef struct Nod Nod;
typedef struct DLlist Dllist;

 struct Nod {
	int nr;
	Nod* next;
	Nod* prev;
};

 struct DLlist {
	Nod* start;
	Nod* end;
};

void insereaza_la_inceput(Dllist* list, int nr)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->nr = nr;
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

void insereaza_la_inceput2(Dllist* list, int nr)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->nr = nr;
	nou->next = list->start;
	nou->prev = NULL;

	if (list->start != NULL)
	{
		list->start->prev = nou;

	}
	else
	{
		list->end = NULL;
	}
	list->start = nou;
}

void adauga_la_sfarsit(Dllist* list, int nr)
{
	Nod* nou = malloc(sizeof(Nod));
	nou->nr = nr;
	nou->next = NULL;
	nou->prev = list->end->prev;

	if (list->end != NULL)// daca exista un nod DEJA in lista
	{
		list->end->next = nou;
	}
	else
	{
		list->start = nou;
	}

	list->end = nou;
}

int delete_from_end(Dllist* list)
{
	if (list->start != NULL)
	{
		Nod* to_be_deleted = list->end;
		int nr = to_be_deleted->nr;
		if (list->end->prev)
		{
			list->end = list->end->prev;
			list->end->next = NULL;
			free(to_be_deleted);
		}
		else
		{
			list->start = NULL;
			list->end = NULL;
			free(to_be_deleted);
		}
		return nr;
	}
	else
	{
		printf("Lista e goala!");
		return -1;
	}

}

void delete_from_start(Dllist* list, int nr)
{
	if (list->start)
	{
		Nod* to_be_deleted = list->start;
		int nr = to_be_deleted->nr;
		if (list->start->next)
		{
			list->start = list->start->next;
			list->start->prev = NULL;
			free(to_be_deleted);
		}
		else
		{
			list->start = NULL;
			list->end = NULL;
			free(to_be_deleted);
		}
		return nr;
	}
	else
	{
		printf("Lista e goala!");
		return -1;
	}
}

void afisare_lista_de_la_inceput(Dllist list)
{
	if (list.start)
	{
		while (list.start)
		{
			printf("%d -> ", list.start->nr);
			list.start = list.start->next;
		}
		printf("NULL");
	}
	else
	{
		printf("Lista e goala!");
	}
}

void afisare_de_la_sfarsit(Dllist list)
{
	if (list.end)
	{
		printf("NULL <- ");
		while (list.end)
		{
			printf("%d <- ", list.end->nr);
			list.end = list.end->prev;
		}
		
	}
	else
	{
		printf("Lista e goala!");
	}
}


int main()
{

	Dllist list;
	list.start = NULL;
	list.end = NULL;
	insereaza_la_inceput(&list, 1);
	//afisare_lista_de_la_inceput(list);
	insereaza_la_inceput(&list, 2);
	insereaza_la_inceput(&list, 3);
	insereaza_la_inceput(&list, 7);

	afisare_lista_de_la_inceput(list);
	printf("\n");
	afisare_de_la_sfarsit(list);



	return 0;
}