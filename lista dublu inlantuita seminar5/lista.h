#pragma once

typedef struct Car Car;
struct Car {
	int an;
	char* marca;
	float cc;
};

typedef struct Nod Nod;
struct Nod {
	Car informatie;
	Nod* next;
	Nod* prev;

};

typedef struct Dllist Dllist;
struct Dllist {
	Nod* start;
	Nod* end;
};
void readCarsFromFile(Dllist* start, int* noCars, const char* fileName);
void afiseaza_de_la_inceput(Dllist list);
