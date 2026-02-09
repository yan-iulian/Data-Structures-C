#include "lista.h";
#include <stdio.h>


float main()
{
	int nr = 0;
	Dllist list;
	list.end = NULL;
	list.start = NULL;
	readCarsFromFile(&list, &nr, "data.txt");
	afiseaza_de_la_inceput(list);




	return 0;
}