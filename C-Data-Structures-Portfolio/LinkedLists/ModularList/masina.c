#define _CRT_SECURE_NO_WARNINGS

#include <string.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include "masini.h"


 Car citesteOMasinaDinFisier(FILE* f)
{
	char buffer[128];
	fgets(buffer, 128, f);
	Car car;
	char* carData = NULL;
	carData = strtok(buffer, ",");
	car.an = atoi(carData);
	carData = strtok(NULL, ",");
	car.marca =(char*) malloc(sizeof(char) * (1 + strlen(carData)));
	strcpy(car.marca, carData);
	carData = strtok(NULL, ",");
	car.cc = atof(carData);
	return car;
}

 void citesteFisierulCuMasini(Car** listaMasini,int *nrMasini,char* nume_fisier)
{
	FILE* f = fopen(nume_fisier, "r");
	char buffer[128];
	fgets(buffer, 128, f);
	*nrMasini = atoi(buffer);
	*listaMasini = malloc(sizeof(Car) * *nrMasini);
	for (int i = 0; i < (*nrMasini); i++)
		(*listaMasini)[i] = citesteOMasinaDinFisier(f);
	fclose(f);
}

 void afiseazaMasina(Car c)
{
	printf("\n%s din anul %d are capacitatea cilindrica de %5.2f", c.marca, c.an, c.cc);
}

