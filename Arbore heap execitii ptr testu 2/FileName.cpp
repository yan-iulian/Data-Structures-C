#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
typedef struct Produs Produs;
struct Produs{
    char* nume;
    float pret;
    int cantitate;
    char* categorie;
};

typedef struct Heap Heap;
struct Heap {
     Produs* produse;
     int dim;
};


void swapProducts(Produs* p1, Produs* p2)
{
    Produs aux = *p1;
    *p1 = *p2;
    *p2 = aux;
}

Heap initHeap()
{
    Heap heap;
    heap.dim = 0;
    heap.produse = malloc(heap.dim * sizeof(Produs));
    return heap;
}

void insertInHeap(Heap* heap, Produs produs)
{
    heap->dim += 1;
    heap->produse = realloc(heap->produse, heap->dim*sizeof(Produs));
    
    int index_element = heap->dim - 1;
    heap->produse[index_element] = produs;

    int index_parent = (index_element -1) /2;

    while (heap->produse[index_element].pret > heap->produse[index_parent].pret)
    {
        swapProducts(&(heap->produse[index_element]), &(heap->produse[index_parent]));
        index_element = index_parent;
        index_parent = (index_element -1 ) /2;
    }
}


Produs readOneProductFromFile(FILE* f)
{
    Produs p;
    char buffer[120];
    fgets(buffer, 120, f);
    char* data = NULL;

    data = strtok(buffer, ",");
    p.nume = malloc((strlen(data) + 1) * sizeof(char));
    strcpy(p.nume, data);

    data = strtok(NULL, ",");
    p.pret = atof(data);

    data = strtok(NULL, ",");
    p.cantitate = atoi(data);

    data = strtok(NULL, ",");
    p.categorie = malloc((strlen(data) + 1) * sizeof(char));
    strcpy(p.categorie, data);

    return p;
}


void readFile(char* fileName, Heap* heap)
{
    FILE* f = fopen(fileName, "r");
    while (!feof(f))
        insertInHeap(heap, readOneProductFromFile(f));
}

void printProduct(Produs p)
{
    printf("%5.2f , %-10s , %d , %10s \n", p.pret, p.nume, p.cantitate, p.categorie);
}

void printHeap(Heap h)
{
    for (int i = 0; i < h.dim; i++)
        printProduct(h.produse[i]);
}


void heapify(Heap* heap, int index)
{
    int largest = index;
    int stanga = 2 * index + 1;
    int dreapta = 2 * index + 2;

    if (stanga < heap->dim &&heap->produse[largest].pret < heap->produse[stanga].pret)
        largest = stanga;
    if (dreapta < heap->dim && heap->produse[largest].pret < heap->produse[dreapta].pret )
        largest = dreapta;

    if (largest != index)
    {
        swapProducts(&(heap->produse[largest]), &(heap->produse[index]));
        heapify(heap, largest);
    }
    
}

Heap buildHeap(Produs* produse, int dim)
{
    Heap heap;
    heap.dim = dim;
    heap.produse = malloc(sizeof(Produs) * heap.dim);
    for (int i = 0; i < heap.dim; i++)
        heap.produse[i] = produse[i];

    int startIndex = heap.dim / 2 - 1;
    for (int i = startIndex; i >= 0; i--)
        heapify(&heap, i);
    return heap;
}


Produs extractMaxProduct(Heap* heap)
{
    Produs produs = heap->produse[0];

    heap->produse[0] = heap->produse[heap->dim - 1];
    heap->dim -= 1;
    heap->produse = realloc(heap->produse, sizeof(Produs) * heap->dim);
    heapify(heap, 0);

    return produs;
    
}

Produs extractMinProduct(Heap* heap)
{
    int startIndex = (heap->dim / 2) - 1;
    int minIndex = startIndex;
    for (int i = startIndex; i < heap->dim; i++)
        if (heap->produse[i].pret < heap->produse[startIndex].pret)
            minIndex = i;

    Produs min = heap->produse[minIndex];
    heap->produse[minIndex] = heap->produse[heap->dim - 1];
    heap->dim -= 1;
    heap->produse = realloc(heap->produse, heap->dim * sizeof(Produs));

    return min;


}



int main()
{
    Heap heap = initHeap();

    readFile("Produse.txt", &heap);
    printHeap(heap);

    printf("\n\n\n\n\n");

    Produs produse[200];
    for (int i = 0; i < 200; i++)
    {
        Produs produs = { .pret = i * 1000 + 20, .cantitate = i + 12 * 21 + 2 * i / 9,.categorie = "Categorie" , .nume = "Denumire" };
        produse[i] = produs;
    }

    Heap heap2 = buildHeap(produse, 200);
    printHeap(heap2);

    printf("\nPretul maxim este: ");
    Produs p1 = extractMaxProduct(&heap2);
    printProduct(p1);
    printf("\nPretul minim este: ");
    Produs p2 = extractMinProduct(&heap2);
    printProduct(p2);

    printHeap(heap2);


    return 0;
}