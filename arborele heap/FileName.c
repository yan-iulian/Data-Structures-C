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
	fgets(buffer, 120,f);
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

	Heap heap2=buildHeap(tasks, 10);
	printHeap(heap2);


	return 0;
}