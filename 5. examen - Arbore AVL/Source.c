#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>


typedef struct Masina Masina;
typedef struct Tree AVL;

struct Masina {
	int id;
	int an;
	char* nume;
	float capacitate;
};

struct Tree {
	Masina car;
	AVL* dreapta;
	AVL* stanga;
};

Masina readMasina(FILE* f)
{
	char buffer[100];
	Masina car;
	fgets(buffer, 100, f);
	char* data = NULL;
	data = strtok(buffer, ",");
	car.id = atoi(data);
	data = strtok(NULL, ",");
	car.an = atoi(data);
	data = strtok(NULL, ",");
	car.nume = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(car.nume, data);
	data = strtok(NULL, ",");
	car.capacitate = atof(data);

	return car;
}


void rotatieDreapta(AVL** radacina)
{
	AVL* aux = (*radacina)->stanga;
	(*radacina)->stanga = aux->dreapta;
	aux->dreapta = *radacina;
	*radacina = aux;

}

void rotatieStanga(AVL** radacina)
{
	AVL* aux = (*radacina)->dreapta;
	(*radacina)->dreapta = aux->stanga;
	aux->stanga = *radacina;
	*radacina = aux;
}

int treeHeight(AVL* radacina)
{
	if (radacina)
	{
		int dreapta = treeHeight(radacina->dreapta);
		int stanga = treeHeight(radacina->stanga);

		return 1 + (dreapta > stanga ? dreapta : stanga);
	}
	else
		return 0;
}

int balanceFactor(AVL* radacina)
{
	if (radacina)
	{
		int dreapta = treeHeight(radacina->dreapta);
		int stanga = treeHeight(radacina->stanga);
		return dreapta - stanga;
	}
	else
		return 0;
}

void insertInAVL(AVL** radacina, Masina m)
{
	
	if (*radacina)
	{
		if ((*radacina)->car.id > m.id)
			insertInAVL(&(*radacina)->stanga, m);
		else
			insertInAVL(&(*radacina)->dreapta, m);

		int balanceValue = balanceFactor(*radacina);


		if (balanceValue == 2)
		{
			if (balanceFactor((*radacina)->dreapta) == 1)
				rotatieStanga(radacina);
			else
			{
				rotatieDreapta(&(*radacina)->dreapta);
				rotatieStanga(radacina);
			}
		}

		if (balanceValue == -2)
		{
			if (balanceFactor((*radacina)->stanga) == -2)
				rotatieDreapta(radacina);
			else
			{
				rotatieStanga(&(*radacina)->dreapta);
				rotatieDreapta(radacina);
			}
		}

	}
	else
	{
		AVL* nod = malloc(sizeof(AVL));
		nod->car = m;
		nod->dreapta = NULL;
		nod->stanga = NULL;
		*radacina = nod;
	}


}

void printCar(Masina car)
{
	printf("%-5d %20s %6.2f c.c\n", car.an, car.nume, car.capacitate);
}

void printAVL(AVL* radacina, int space)
{
	if (radacina)
	{
		space += 10;
		printAVL(radacina->dreapta, space);
		
		printf("\n");

		for (int i = 10; i < space; i++)
			printf(" ");

		
		printf("%d", radacina->car.id);

		printAVL(radacina->stanga, space);
	}
}

void readFile(char* fileName, AVL** radacina)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertInAVL(radacina, readMasina(f));
	fclose(f);
}

int main()
{
	AVL* radacina = NULL;
	readFile("Masini.txt",&radacina);

	printAVL(radacina, 15);


	return 0;
}