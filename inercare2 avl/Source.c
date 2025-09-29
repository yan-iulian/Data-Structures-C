#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>

typedef struct FileProperties Fp;
typedef struct TreeNode AVL;

struct FileProperties {
	int id;
	char* fileName;

};

struct TreeNode {
	Fp fp;
	AVL* stanga;
	AVL* dreapta;

};


int heightAVL(AVL* tree)
{
	if (tree)
	{
		int inaltimeStanga = heightAVL(tree->stanga);
		int inaltimeDreapta = heightAVL(tree->dreapta);

		return 1 + (inaltimeDreapta > inaltimeStanga ? inaltimeDreapta : inaltimeStanga);
	}
	else return 0;

}


int balanceFactor(AVL* tree)
{
	if (tree)
	{
		int inaltimeStanga = heightAVL(tree->stanga);
		int inaltimeDreapta = heightAVL(tree->dreapta);

		return inaltimeDreapta-inaltimeStanga;
	}
	else return 0;

}

void rotateDreapta(AVL** radacina)
{
	AVL* aux = (*radacina)->stanga;
	(*radacina)->stanga = aux->dreapta;
	aux->dreapta = *radacina;
	*radacina = aux;
}

void rotateStanga(AVL** radacina)
{
	AVL* aux = (*radacina)->dreapta;
	(*radacina)->dreapta = aux->stanga;
	aux->stanga = *radacina;
	*radacina = aux;

}

void insertInAVL(AVL** radacina, Fp fp) {
	if (*radacina)
	{
		if (fp.id < (*radacina)->fp.id)
			insertInAVL(&(*radacina)->stanga, fp);
		else
			insertInAVL(&(*radacina)->dreapta, fp);

		int balanceValue = balanceFactor(*radacina);

		if (balanceValue == 2)
		{
			if (balanceFactor((*radacina)->dreapta) == 1)
				rotateStanga(radacina);
			else
			{
				rotateDreapta(&(*radacina)->dreapta);
				rotateStanga(radacina);
			}
		}
		if (balanceValue == -2)
		{
			if (balanceFactor((*radacina)->stanga) == -1)
				rotateDreapta(radacina);
			else
			{
				rotateStanga(&(*radacina)->stanga);
				rotateDreapta(radacina);
			}
		}
	}
	else
	{
		AVL* aux = malloc(sizeof(AVL));
		aux->dreapta = NULL;
		aux->stanga = NULL;
		aux->fp = fp;
		*radacina = aux;
	}
}

void printFp(Fp fp) {
	printf("%d : %-40s", fp.id, fp.fileName);
}

void printAVL(AVL* tree, int space)
{
	if (tree)
	{
		space += 10;

		printAVL(tree->dreapta, space);
		printf("\n");

		for (int i = 0; i < space; i++)
			printf(" ");

		printf("%d", tree->fp.id);
		printAVL(tree->stanga, space);
	}

}

Fp readOneFp(FILE* f)
{
	char buffer[120];
	Fp fp;
	fgets(buffer, 120, f);
	char* data = NULL;

	data = strtok(buffer, ",");
	fp.id = atoi(data);

	data = strtok(NULL, ",");
	fp.fileName = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(fp.fileName, data);

	return fp;


}

void readFile(char* fileName, AVL** tree)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertInAVL(tree, readOneFp(f));
}

int main() {

	AVL* tree = NULL;

	readFile("Files.txt", &tree);
	printAVL(tree, 10);




	return 0;
}