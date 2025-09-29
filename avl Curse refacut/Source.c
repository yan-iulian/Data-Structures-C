#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

typedef struct Data Data;

struct Data {
	int zi;
	char* luna;
	int an;
};

typedef struct CursaAeriana CA;

struct CursaAeriana {
	int id;
	char* cod;
	char* destinatie;
	Data dataPlecare;
	short int nrMinuteIntarziere;

};

typedef struct TreeNode AVL;
struct TreeNode {
	CA cursa;
	AVL* stanga;
	AVL* dreapta;
};

int heightAVL(AVL* tree)
{
	if (tree)
	{
		int heightDreapta = heightAVL(tree->dreapta);
		int heightStanga = heightAVL(tree->stanga);

		return 1 + (heightDreapta > heightStanga ? heightDreapta : heightStanga);
	}
	else
		return 0;
}

int balanceFactor(AVL* tree)
{
	if (tree)
	{
		int heightDreapta = heightAVL(tree->dreapta);
		int heightStanga = heightAVL(tree->stanga);
		return heightDreapta - heightStanga;
	}
	else
		return 0;
}

void rotireDreapta(AVL** tree)
{
	AVL* aux = (*tree)->stanga;
	(*tree)->stanga = aux->dreapta;
	aux->dreapta = *tree;
	*tree = aux;
}

void rotireStanga(AVL** tree)
{
	AVL* aux = (*tree)->dreapta;
	(*tree)->dreapta = aux->stanga;
	aux->stanga = *tree;
	*tree = aux;
}

void insertInAVL(AVL** tree, CA ca)
{
	if(*tree)
	{
		if (ca.id > (*tree)->cursa.id)
			insertInAVL(&(*tree)->dreapta, ca);
		else
			insertInAVL(&(*tree)->stanga, ca);

		int balanceValue = balanceFactor(*tree);

		if (balanceValue == 2) //arborele e dezechilibrat la dreapta
		{
			if (balanceFactor((*tree)->dreapta) == 1)
				rotireStanga(tree);
			else
			{
				rotireDreapta((*tree)->dreapta);
				rotireStanga(tree);
			}
		}

		if (balanceValue == -2) //arborele e dezechilibrat la stanga
		{
			if (balanceFactor(&(*tree)->stanga) == -1)
				rotireDreapta(tree);
			else
			{
				rotireStanga(&(*tree)->stanga);
				rotireDreapta(tree);
			}
		}
	}
	else
	{
		AVL* nou = malloc(sizeof(AVL));
		nou->cursa = ca;
		nou->dreapta = NULL;
		nou->stanga = NULL;
		*tree = nou;
	}
}

void printAVL(AVL* tree, int space)
{
	if(tree)
	{
		space += 10;
		printAVL(tree->dreapta, space);
		printf("\n");
		for (int i = 10; i < space; i++)
			printf(" ");
		printf("%d ", tree->cursa.id);
		printAVL(tree->stanga, space);
	}
}

CA readOneTree(FILE* f)
{
	char buffer[120];
	CA ca;
	fgets(buffer, 120, f);
	char* data = NULL;

	data = strtok(buffer, ",");
	ca.id = atoi(data);

	data = strtok(NULL, ",");
	ca.cod = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(ca.cod, data);

	data = strtok(NULL, ",");
	ca.destinatie = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(ca.destinatie, data);

	data = strtok(NULL, ",");
	ca.dataPlecare.zi = atoi(data);

	data = strtok(NULL, ",");
	ca.dataPlecare.luna = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(ca.dataPlecare.luna, data);

	data = strtok(NULL, ",");
	ca.dataPlecare.an = atoi(data);

	data = strtok(NULL, ",");
	ca.nrMinuteIntarziere = atoi(data);


	return ca;
}

void readFile(char* fileName, AVL** tree)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertInAVL(tree, readOneTree(f));

	fclose(f);
}

void insertInVector(CA** vector, AVL* tree,int *dim)
{
	if (tree)
	{
		insertInVector(vector, tree->dreapta, dim);
		insertInVector(vector, tree->stanga, dim);
		if ((*tree).cursa.nrMinuteIntarziere == 0)
		{
			(*dim)++;
			*vector = realloc(*vector, (*dim) * sizeof(CA));
			(*vector)[*dim - 1] = (*tree).cursa;
		}
	}
}

void countNodes(AVL* tree,int *nr)
{
	
	if (tree)
	{
		countNodes(tree->dreapta, nr);
		countNodes(tree->stanga, nr);
		if (tree->cursa.nrMinuteIntarziere == 0)
			(*nr)++;
	}
}



int main()
{
	AVL* avl = NULL;
	readFile("Curse.txt", &avl);
	printAVL(avl, 15);

	CA* vector = NULL;
	int dim = 0;
	insertInVector(&vector, avl, &dim);
	printf("\n\n\n");
	for (int i = 0; i < dim; i++)
		printf("%d %-10s ", vector[i].id, vector[i].cod);

	int nr = 0;
	countNodes(avl, &nr);
	printf("\n%d", nr);

	return 0;
}