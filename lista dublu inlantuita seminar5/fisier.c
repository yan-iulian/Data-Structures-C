#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include "lista.h"
//#include "lista.c"


//Car citeste_o_masina(FILE *f)
//{
//	Car c;
//	char buffer[128];
//
//	fgets(buffer, 128, f);
//
//	char* data = NULL;
//
//	data = strtok(buffer, ",");
//	c.an = atoi(data);
//
//	data = strtok(NULL, ",");
//	c.marca = malloc((strlen(data) + 1) * sizeof(char));
//	strcpy(c.marca, data);
//
//	data = strtok(NULL, ",");
//	c.cc = atof(data);
//
//
//	return c;
//
//}
//
//void citeste_toate_masinile(Dllist* list, int* nr, const char* fileName)
//{
//	FILE* f = fopen(fileName, "r");
//
//	*nr = 0;
//	while (!feof(f))
//	{
//		adauga_la_inceput(list, citeste_o_masina(f));
//		(*nr)++;
//
//	}
//
//
//	fclose(f);
//}

Car readCarFromFile(FILE* f) {

	char buffer[128];

	fgets(buffer,128, f);

	Car car;

	char* carData = NULL;

	carData = strtok(buffer, ",");
	car.an = atoi(carData);

	carData = strtok(NULL, ",");
	car.marca = malloc((strlen(carData) + 1) * sizeof(char));
	strcpy(car.marca, carData);

	carData = strtok(NULL, ",");
	car.cc = atof(carData);

	return car;

}

void readCarsFromFile(Dllist* start, int* noCars, const char* fileName) {

	FILE* f;
	f = fopen(fileName, "r");

	// Comentam liniile urmatoare pentru ca vom folosi functia feof() pentru a determina finalul fisierului
	// Pastram totusi parametrul noCars si il vom incrementa in while, in cazul in care avem nevoie de numarul de masini in main

	// char buffer[LINESIZE];
	// fgets(buffer, LINESIZE, f);

	// *noCars = (int)strtol(buffer, NULL, 10);

	while (!feof(f)) {
		insertAtEnd(start, readCarFromFile(f));
		*noCars += 1;
	}

	fclose(f);

}