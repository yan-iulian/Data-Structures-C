#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>


typedef struct Masina Masina;
typedef struct TreeHeap Heap;

struct Masina {
	int id;
	int an;
	char* nume;
	float capacitate;
};

struct TreeHeap {
	int dim;
	Masina* masini;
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

Heap initHeap()
{
	Heap heap;
	heap.dim = 0;
	heap.masini = malloc(sizeof(Masina) * heap.dim);
	return heap;
}

void swap(Masina* m1, Masina* m2)
{
	Masina aux = *m1;
	*m1 = *m2;
	*m2 = aux;
}


void insertInHeap(Heap* heap, Masina m)
{
	heap->dim++;

	heap->masini = realloc(heap->masini, heap->dim * sizeof(Masina));

	int indexElement = heap->dim - 1;
	heap->masini[indexElement] = m;
	int indexParent = (indexElement - 1) / 2;

	while (heap->masini[indexParent].id < heap->masini[indexElement].id)
	{
		swap(&heap->masini[indexElement], &heap->masini[indexParent]);
		indexElement = indexParent;
		indexParent = (indexElement - 1) / 2;
	}

}


void heapify(Heap* heap, int index)
{
	int largest = index;
	int stanga = 2 * index + 1;
	int dreapta = 2 * index + 2;

	if (stanga < heap->dim && heap->masini[largest].id < heap->masini[stanga].id)
		largest = stanga;
	if (dreapta < heap->dim && heap->masini[largest].id < heap->masini[dreapta].id)
		largest = dreapta;

	if (index != largest)
	{
		swap(&heap->masini[largest], &heap->masini[index]);
		heapify(heap,largest);
	}
}


Heap buildheap(Masina* masini, int dim)
{
	Heap heap;
	heap.dim = dim;
	heap.masini = malloc(sizeof(Masina) * heap.dim);
	for (int i = 0; i < dim; i++)
		heap.masini[i] = masini[i];

	int indexStart = heap.dim / 2 - 1;
	for (int i = indexStart; i >= 0; i--)
		heapify(&heap, i);

	return heap;
}

void printCar(Masina c)
{
	printf("%2d.      %5d  %20s  %-5.2f  \n", c.id, c.an, c.nume, c.capacitate);
}

void printHeap(Heap heap)
{
	for (int i = 0; i < heap.dim; i++)
		printCar(heap.masini[i]);
}

void readFile(char* fileName, Heap* heap)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertInHeap(heap, readMasina(f));

	fclose(f);
}



int main()
{
	Heap heap = initHeap();
	readFile("Masini.txt",&heap);
	printHeap(heap);

	Masina* masini = malloc(5*sizeof(Masina));

	for (int i = 0; i < 5; i++)
	{
		Masina masina = { .id = i,.nume = "Name",.an = 1000, .capacitate = 0.0 };
		masini[i] = masina;
	}
	

	Heap heap2 = buildheap(masini, 5);
	printf("\n\n\n");
	printHeap(heap2);

	

	return 0;
}