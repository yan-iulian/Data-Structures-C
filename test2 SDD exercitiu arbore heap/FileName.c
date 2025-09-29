#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <stdlib.h>


typedef struct Depozit Depozit;
typedef struct Heap Heap;

struct Depozit {
	char* denumire;
	int prioritate;
};
struct Heap {
	Depozit* depozite;
	int dim;
};

void swapElements(Depozit* d1, Depozit* d2)
{
	Depozit aux = *d1;
	*d1 = *d2;
	*d2 = aux;
}

void insertInHeap(Heap** heap, Depozit depozit)
{
	(*heap)->dim += 1;

	(*heap)->depozite = realloc((*heap)->depozite, (*heap)->dim * sizeof(Depozit));

	int index_element = (*heap)->dim - 1;

	(*heap)->depozite[(*heap)->dim - 1] = depozit;

	int index_parinte = (index_element - 1) / 2;
	
	while ((*heap)->depozite[index_parinte].prioritate < (*heap)->depozite[index_element].prioritate)
	{
		swapElements(&(*heap)->depozite[index_parinte], &(*heap)->depozite[index_element]);
		index_element = index_parinte;
		index_parinte = (index_element - 1) / 2;
	}

}


Depozit readOneDepozitFromFile(FILE* f)
{
	char buffer[120];
	Depozit depozit;
	fgets(buffer, 120, f);

	char* data = NULL;

	data = strtok(buffer, ",");
	depozit.prioritate = atoi(data);

	data = strtok(NULL, ",");
	depozit.denumire = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(depozit.denumire, data);

	return depozit;

}

void readAllFile(char* fileName, Heap** heap)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertInHeap(heap, readOneDepozitFromFile(f));

}

Heap* initHeap()
{
	Heap* heap = malloc(sizeof(Heap));
	heap->dim = 0;
	heap->depozite = NULL;
	return heap;
}

void printDepozit(Depozit depozit)
{
	printf("%d : %s\n", depozit.prioritate, depozit.denumire);
}

void printHeap(Heap heap)
{
	for (int i = 0; i < heap.dim; i++)
		printDepozit(heap.depozite[i]);
}


void heapify(Heap heap, int index)
{
	int cel_mai_mare = index;
	int stanga = 2 * index + 1;
	int dreapta = 2 * index + 2;

	if (stanga < heap.dim && heap.depozite[cel_mai_mare].prioritate < heap.depozite[stanga].prioritate)
		cel_mai_mare = stanga;
	if (dreapta < heap.dim && heap.depozite[cel_mai_mare].prioritate < heap.depozite[dreapta].prioritate)
		cel_mai_mare = dreapta;

	if (cel_mai_mare != index)
	{
		swapElements(&heap.depozite[index], &heap.depozite[cel_mai_mare]);
		heapify(heap, cel_mai_mare);
	}
}		

Heap buildHeap(Depozit* depozite, int dim)
{
	Heap heap;
	heap.dim = dim;
	heap.depozite = malloc(heap.dim * sizeof(Depozit));
	for (int i = 0; i < heap.dim; i++)
		heap.depozite[i] = depozite[i];

	int indice_max = heap.dim / 2 - 1;
	for (int i = indice_max; i >= 0; i--)
		heapify(heap, i);
	return heap;
}




int main()
{
	Heap* heap = initHeap();

	readAllFile("Depozite.txt", &heap);
	printHeap(*heap);
	

	Depozit depozite[121];
	for (int i = 0; i < 121; i++)
	{
		 Depozit d= { .prioritate = 12 * i - 5, .denumire = "Depozit"};
		 depozite[i] = d;
	}
	
	printf("\n\n\n");
	Heap heap2 = buildHeap(depozite, 121);
	printHeap(heap2);

}

