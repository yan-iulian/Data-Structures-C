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

		return 1 + (heightStanga > heightDreapta ? heightStanga : heightDreapta);
	}
	else return 0;
}

int balanceFactor(AVL* tree)
{
	if (tree)
	{
		int heightStanga = heightAVL(tree->stanga);
		int heightDreapta = heightAVL(tree->dreapta);

		return heightDreapta - heightStanga;
	}
	else return 0;
}

void rotireDreapta(AVL** tree)
{
	AVL* aux = (*tree)->stanga;
	(*tree)->stanga = aux->dreapta;
	aux->dreapta = *tree;
	*tree = aux;
}

void rotireStanga(AVL** radacina)
{
	AVL* aux = (*radacina)->dreapta;
	(*radacina)->dreapta = aux->stanga;
	aux->stanga = *radacina;
	*radacina = aux;
}

void insertInAVL(AVL** tree, CA ca)
{
	if (*tree)
	{
		if (ca.id > (*tree)->cursa.id)
			insertInAVL(&(*tree)->dreapta, ca);
		else insertInAVL(&(*tree)->stanga, ca);

		int balanceValue = balanceFactor(*tree);

		if (balanceValue == 2)
		{
			if (balanceFactor((*tree)->dreapta) == 1)
				rotireStanga(tree);
			else
			{
				rotireDreapta(&(*tree)->dreapta);
				rotireStanga(tree);
			}
		}

		if (balanceValue == -2)  //e debalansat stanga , e mai greu, mai mult in stanga
		{
			if (balanceFactor((*tree)->stanga) == 1)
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

//dreapta,radacina,stanga 
void printAVLTree(AVL* tree, int space)
{
	if (tree)
	{
		space += 15;
		printAVLTree(tree->dreapta, space);
		printf("\n");
		for (int i = 15; i < space; i++)
			printf(" ");
		printf("%d ", tree->cursa.id);
		printAVLTree(tree->stanga, space);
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
	ca.destinatie= malloc((strlen(data) + 1) * sizeof(char));
	strcpy(ca.destinatie, data);

	data = strtok(NULL, ",");
	ca.dataPlecare.zi = atoi(data);

	data = strtok(NULL, ",");
	ca.dataPlecare.luna= malloc((strlen(data) + 1) * sizeof(char));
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

void adaugaInVector(AVL* tree, CA** vector, int* dim) {
	
	if (tree) {
		adaugaInVector(tree->stanga, vector, dim);
		if (tree->cursa.nrMinuteIntarziere == 0)
		{
			(*dim)++;
			*vector = realloc(*vector, *dim * sizeof(CA));
			(*vector)[(*dim) - 1] = tree->cursa;
		}
		adaugaInVector(tree->dreapta,vector,dim);
			
	}
}

CA* parcurgereInOrder(AVL* tree, int* dim)
{
	*dim = 0;
	CA* vector = NULL;
	adaugaInVector(tree, &vector, dim);
	return vector;
}




CA deleteCAFromAVL(AVL** radacina, int id)
{
	CA toBeDeleted = { .cod = "0",.id = 0,.dataPlecare.zi = 0,.dataPlecare.luna="0",.dataPlecare.an = 0,.destinatie = " ",.nrMinuteIntarziere = 0 };

	if (!radacina || !*radacina)
		return toBeDeleted;

	if (id < (*radacina)->cursa.id)
		toBeDeleted = deleteCAFromAVL(&(*radacina)->stanga, id);
	else if (id > (*radacina)->cursa.id)
		toBeDeleted = deleteCAFromAVL(&(*radacina)->dreapta, id);
	else
	{
		toBeDeleted = (*radacina)->cursa;

		if (!(*radacina)->dreapta || !(*radacina)->stanga)
		{
			AVL* temp = (*radacina)->stanga ? (*radacina)->stanga : (*radacina)->dreapta;
			free(*radacina);
			*radacina = temp;
		}
		else
		{
			AVL* succesor = (*radacina)->dreapta;
			while (succesor->stanga)
				succesor = succesor->stanga;

			(*radacina)->cursa.id = succesor->cursa.id;

			deleteCAFromAVL(&(*radacina)->dreapta, succesor->cursa.id);

		}
	}
	if(*radacina)
	{
		int balanceValue = balanceFactor(*radacina);

		if (balanceValue == 2)
		{
			if (balanceFactor((*radacina)->dreapta) == 1)
				rotireStanga(radacina);
			else
			{
				rotireDreapta(&(*radacina)->dreapta);
				rotireStanga(radacina);
			}
		}

		if (balanceValue == -2)  //e debalansat stanga , e mai greu, mai mult in stanga
		{
			if (balanceFactor((*radacina)->stanga) == 1)
				rotireDreapta(radacina);
			else
			{
				rotireStanga(&(*radacina)->stanga);
				rotireDreapta(radacina);
			}
		}
	}
	return toBeDeleted;
}

int main()
{
	AVL* tree = NULL;
	readFile("Curse.txt", &tree);
	printAVLTree(tree,15);

	int dim;
	CA* vector = parcurgereInOrder(tree, &dim);
	printf("\n");
	for (int i = 0; i < dim; i++)
		printf("%d : %-10s   %hd\n", vector[i].id, vector[i].destinatie, vector[i].nrMinuteIntarziere);

	CA ca = deleteCAFromAVL(&tree, 8);
	printAVLTree(tree, 15);

	return 0;

}