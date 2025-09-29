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

void swap(Heap* nod1, Heap* nod2)
{
	Heap aux = *nod1;
	*nod1 = *nod2;
	*nod2 = aux;

}

void insertInHeap(Heap* heap, CA ca)
{
	heap->dim++;
	heap->curseAeriene = realloc(heap->curseAeriene, heap->dim * sizeof(CA));
	int indexElement = heap->dim - 1;
	heap->curseAeriene[indexElement] = ca;

	int indexParent = (indexElement - 1) / 2;

	while (heap->curseAeriene[indexElement].id > heap->curseAeriene[indexParent].id)
	{
		swap(&heap->curseAeriene[indexElement], &heap->curseAeriene[indexParent]);
		indexElement = indexParent;
		indexParent = (indexElement - 1) / 2;
	}
}

Heap initHeap()
{
	Heap heap;
	heap.dim = 0;
	heap.curseAeriene = malloc(sizeof(CA) * heap.dim);
	return heap;
}


void heapify(Heap* heap, int index)
{
	int largest = index;
	int stanga = 2 * index + 1;
	int dreapta = 2 * index + 2;

	if (dreapta < heap->dim && heap->curseAeriene[largest].id < heap->curseAeriene[dreapta].id)
		largest = dreapta;
	if (stanga < heap->dim && heap->curseAeriene[largest].id < heap->curseAeriene[stanga].id)
		largest = stanga;

	if (largest != index)
	{
		swap(&heap->curseAeriene[largest], &heap->curseAeriene[index]);
		heapify(heap, largest);
	}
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


void count(Heap* heap, int* nr)
{
	for (int i = 0; i < heap->dim; i++)
	{
		if (heap->curseAeriene[i].nrIntarziere == 0)
			(*nr)++;
	}
}

void saveInVector(CA** vector, Heap* heap,int *dimV)
{
	for (int i = 0; i < heap->dim; i += 1)
	{
		if (heap->curseAeriene[i].id < 8)
		{
			(*dimV)++;
			*vector = realloc(*vector, sizeof(CA) * (*dimV));
			(*vector)[(*dimV) - 1] = heap->curseAeriene[i];

		}
	}
}

void freeCursa(CA* ca)
{
	free(ca->cod);
	free(ca->destinatie);
	free(ca->data.luna);
}

void stergereDinHeap(Heap* heap)
{
	if(heap->curseAeriene)
	{
		int i = 0;
		while (i < heap->dim)
		{
			if (heap->curseAeriene[i].id<8)
			{
				freeCursa(&(heap->curseAeriene[i]));
				heap->curseAeriene[i] = heap->curseAeriene[heap->dim - 1];
				heap->dim--;
				heap->curseAeriene = realloc(heap->curseAeriene, sizeof(CA) * heap->dim);
				heapify(heap, i);
			}
			else
				i++;
		}

	}
}

int main()
{
	Heap heap = initHeap();

	readALLFile("Curse.txt", &heap);

	printHeap(heap);

	printf("\n\n\n");
	int n = 0;
	count(&heap, &n);
	printf("Sunt %d curse fara intarziere!", n);

	printf("\n\n\n");
	
	int nr = 0;
	CA* vector = NULL;
	saveInVector(&vector, &heap, &nr);
	for (int i = 0; i < nr; i++)
		printCursa(vector[i]);

	stergereDinHeap(&heap);
	printf("\nS a sters din heap!\n");
	printHeap(heap);

	return 0;
}