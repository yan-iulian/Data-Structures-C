#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

typedef struct CursaAeriana CA;
typedef struct TreeHeap Heap;
typedef struct Data Data;

struct Data {
	int zi;
	char* luna;
	int an;
};
struct CursaAeriana {
	int id;
	short int nrIntarziere;
	char* cod;
	char* destinatie;
	Data data;

};
struct TreeHeap
{
	int dim;
	CA* curseAeriene;
};

void swapNodes(CA* ca1, CA* ca2)
{
	CA aux = *ca1;
	*ca1 = *ca2;
	*ca2 = aux;
}

Heap initHeap()
{
	Heap heap;
	heap.dim = 0;
	heap.curseAeriene = malloc(heap.dim * sizeof(CA));
	return heap;
}

void insertInHeap(Heap* heap, CA ca) {

	heap->dim++;
	heap->curseAeriene = realloc(heap->curseAeriene, heap->dim * sizeof(CA));
	int indexElement = heap->dim - 1;
	heap->curseAeriene[indexElement] = ca;

	int indexParent = (indexElement - 1) / 2;
	while (heap->curseAeriene[indexElement].id > heap->curseAeriene[indexParent].id)
	{
		swapNodes(&(heap->curseAeriene[indexElement]), &(heap->curseAeriene[indexParent]));
		indexElement = indexParent;
		indexParent = (indexElement - 1) / 2;

	}
}

CA readOneFromFile(FILE* f)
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
	ca.data.zi = atoi(data);

	data = strtok(NULL, ",");
	ca.data.luna = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(ca.data.luna, data);

	data = strtok(NULL, ",");
	ca.data.an = atoi(data);

	data = strtok(NULL, ",");
	ca.nrIntarziere = atoi(data);


	return ca;

}

void readALLFile(char* fileName, Heap* heap)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertInHeap(heap, readOneFromFile(f));

	fclose(f);

}

void printCursa(CA ca)
{
	printf("%d: %-6s %-10s %d %-12s %d cu %d min INT\n",
		ca.id, ca.cod, ca.destinatie, ca.data.zi, ca.data.luna, ca.data.an, ca.nrIntarziere);
}


void printHeap(Heap heap)
{
	for (int i = 0; i < heap.dim; i++)
		printCursa(heap.curseAeriene[i]);
}

void heapify(Heap* heap, int index)
{
	int largest = index;
	int stanga = 2 * index + 1;
	int dreapta = 2 * index + 2;
	if (stanga < heap->dim && heap->curseAeriene[largest].id < heap->curseAeriene[stanga].id)
		largest = stanga;
	if (dreapta < heap->dim && heap->curseAeriene[largest].id < heap->curseAeriene[dreapta].id)
		largest = dreapta;

	if (largest != index)
	{
		swapNodes(&heap->curseAeriene[largest], &heap->curseAeriene[index]); // de ce nu e heap->curseAeriene[largest]???
		heapify(heap, largest);
	}
}


Heap buildHeap(CA* curseAeriene, int dim)
{
	Heap heap;
	heap.dim = dim;
	heap.curseAeriene = malloc(heap.dim * sizeof(CA));
	for (int i = 0; i < heap.dim; i++)
		heap.curseAeriene[i] = curseAeriene[i];

	int startIndex = heap.dim / 2 - 1;
	for (int i = startIndex; i >= 0; i--)
		heapify(&heap, i);

	return heap;
}

int countDelays(Heap heap)
{
	int nr=0;
	for (int i = 0; i < heap.dim; i++)
		if (heap.curseAeriene[i].nrIntarziere == 0)
			nr++;
	return nr;
}

void freeCursa(CA* ca)
{
	free(ca->cod);
	free(ca->destinatie);
	free(ca->data.luna);
}

void deleteDelaysFromHeap(Heap* heap,int nr)
{
	int i = 0;
	while (i < heap->dim)
	{
		if (heap->curseAeriene[i].nrIntarziere==nr)
		{
			freeCursa(&(heap->curseAeriene[i]));
			heap->curseAeriene[i] = heap->curseAeriene[heap->dim - 1];
			heap->dim--;
			heap->curseAeriene = realloc(heap->curseAeriene, heap->dim * sizeof(CA));
			heapify(heap, i);
		}
		else
		{
			i++;
		}
	}
}


void insertIntoVector(Heap heap, CA** vector,int *dimV)
{
	*dimV = 0;
	for (int i = 0; i < heap.dim; i++)
	{
		if (heap.curseAeriene[i].id < 6)
		{
			(*dimV)++;
			*vector = realloc(*vector, (*dimV) * sizeof(CA));
			(*vector)[*dimV - 1] = heap.curseAeriene[i];
		}
	}
}

int main()
{
	Heap heap = initHeap();

	readALLFile("Curse.txt", &heap);
	printHeap(heap);
	
	int nr = countDelays(heap);
	printf("Exista %d zboruri fara intarzieri!\n", nr);


	printf("\n\n\n");
	deleteDelaysFromHeap(&heap, 10);
	printHeap(heap);

	CA *vector=NULL;
	int dimV;

	printf("\n\n\n");
	insertIntoVector(heap, &vector, &dimV);
	for (int i = 0; i < dimV; i++)
		printCursa(vector[i]);

	return 0;
}


