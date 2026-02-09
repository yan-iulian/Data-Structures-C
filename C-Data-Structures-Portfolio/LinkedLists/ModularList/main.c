#define _CRT_SECURE_NO_WARNINGS

#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "masini.h"




int main()
{
	int nrMasini = 0;
	Car* lista = NULL;


	citesteFisierulCuMasini(&lista, &nrMasini, "data.txt");

	for (int i = 0; i < nrMasini; i++)
		afiseazaMasina(lista[i]);
	

	return 0;
}