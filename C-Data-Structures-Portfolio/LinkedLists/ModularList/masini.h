#pragma once
#include <string.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>


typedef struct Car Car;
struct Car
{
	int an;
	char* marca;
	float cc;
};

extern Car citesteOMasinaDinFisier(FILE* f);
extern  void citesteFisierulCuMasini(Car** listaMasini, int* nrMasini, char* nume_fisier);
extern  void afiseazaMasina(Car c);

typedef struct Nod Nod;
struct Nod {
	Car informatie;
	Nod* next;
};

