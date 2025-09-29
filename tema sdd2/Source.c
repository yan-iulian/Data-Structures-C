#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>

typedef struct Heap Heap;
typedef struct Task Task;

struct Task {
	int priority;
	char* description;
};

struct Heap {
	int size;
	Task* tasks;
};


Heap initHeap() {
	Heap heap;
	heap.size = 0;
	heap.tasks = malloc(heap.size * sizeof(Task));
	return heap;
}

void swap(Task* task1, Task* task2) {
	Task aux = *task1;
	*task1 = *task2;
	*task2 = aux;
}

void printTask(Task t) {
	printf("Priority %d : %s\n", t.priority, t.description);
}

void insertHeap(Task task, Heap* heap) {
	heap->size += 1;
	heap->tasks = realloc(heap->tasks, sizeof(Task) * heap->size);


	int  index_element = heap->size - 1;
	heap->tasks[index_element] = task;

	int index_parent = (index_element - 1) / 2;

	while (heap->tasks[index_element].priority > heap->tasks[index_parent].priority)
	{
		swap(&(heap->tasks[index_element]), &(heap->tasks[index_parent]));

		index_element = index_parent;
		index_parent = (index_element - 1) / 2;
	}
}

void printHeap(Heap heap) {
	for (int i = 0; i < heap.size; i++)
		printTask(heap.tasks[i]);

}


void heapify(Heap heap, int index)
{
	int largest = index;
	int left = 2 * index + 1;
	int right = 2 * index + 2;
	if (heap.tasks[left].priority > heap.tasks[largest].priority)
		largest = left;
	if (heap.tasks[right].priority > heap.tasks[largest].priority)
		largest = right;

	if (largest != index) {
		swap(&(heap.tasks[largest]), &(heap.tasks[index]));
		heapify(heap, largest);
	}
}

Heap buildHeap(Task* tasks, int size)
{
	Heap heap;

	heap.size = size;
	heap.tasks = malloc(sizeof(Task) * heap.size);

	for (int i = 0; i < heap.size; i++)
		heap.tasks[i] = tasks[i];

	int index_start = heap.size / 2 - 1;
	for (int i = index_start; i >= 0; i--)
		heapify(heap, i);

	return heap;

}


Task readTaskFromFile(FILE* f)
{
	Task t;

	char buffer[120];
	fgets(buffer, 120, f);
	char* data = NULL;

	data = strtok(buffer, ",");
	t.priority = atoi(buffer);

	data = strtok(NULL, ",");
	t.description = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(t.description, data);

	return t;

}

void readHeap(Heap* heap, char* fileName)
{
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertHeap((readTaskFromFile(f)), heap);
}


//pentru a putea modifica vectorul heap in main :
void heapify2(Heap* heap, int index)
{
	int largest = index;
	int left = 2 * index + 1;
	int right = 2 * index + 2;
	if (left<heap->size && heap->tasks[left].priority > heap->tasks[largest].priority)
		largest = left;
	if (right<heap->size && heap->tasks[right].priority > heap->tasks[largest].priority)
		largest = right;

	if (largest != index) {
		swap(&(heap->tasks[largest]), &(heap->tasks[index]));
		heapify2(heap, largest);
	}
}

Task stergereTaskDinHeap(Heap* heap, int priority)
{
	if (heap->tasks)
	{
		for (int i = 0; i < heap->size; i++)
		{
			if (heap->tasks[i].priority == priority)
			{
				Task toBeReturned;
				toBeReturned.description = malloc(sizeof(char) * (strlen(heap->tasks[i].description) + 1));
				strcpy(toBeReturned.description, heap->tasks[i].description);
				toBeReturned.priority = heap->tasks[i].priority;

				free(heap->tasks[i].description);

				heap->tasks[i].priority = heap->tasks[heap->size-1].priority;
				heap->tasks[i].description = malloc((strlen(heap->tasks[heap->size - 1].description) + 1) * sizeof(char));
				strcpy(heap->tasks[i].description, heap->tasks[heap->size - 1].description);

				heap->size--;
				heap->tasks = realloc(heap->tasks, heap->size * sizeof(Task));
				heapify2(heap, i);
				return toBeReturned;
			}
			else
			{
				Task err = { .priority = 0,.description = "Error" };
				return err;
			}
		}
	}
	else
	{
		Task err = { .priority = 0,.description = "Error" };
		return err;
	}
}

int main()
{
	Heap heap = initHeap();

	readHeap(&heap, "tasks.txt");
	printHeap(heap);

	printf("\n\n\n");
	Task tasks[10];
	for (int i = 0; i < 10; i++)
	{
		Task t = { .priority = i, .description = "New" };
		tasks[i] = t;
	}

	Heap heap2 = buildHeap(tasks, 10);
	printHeap(heap2);

	Task t1 = stergereTaskDinHeap(&heap, 100);
	printf("\n\nTEMA:\n\n");

	printf("\nTask sters :   ");
	printTask(t1);

	printf("\n\nVector de taskuri dupa stergerea unuia din ele: \n\n");
	printHeap(heap);

	return 0;
}