#include <stdio.h>

typedef struct Nod
{
	int valoare;
	struct Nod* urmator;
};

void creeazaNod(Nod** cap, int _valoare)
{
	Nod* nodNou = new Nod();
	nodNou->valoare = _valoare;
	nodNou->urmator = *cap;
	*cap = nodNou;
}

void afiseazaLista(Nod* cap)
{
	printf("\nLista este:\n");
	Nod* curent = cap;
	while (curent != nullptr)
	{
		printf("%d->", curent->valoare);
		curent = curent->urmator;
	}
	printf("NULL\n");
}

void elibereazaLista(Nod* cap)
{
	Nod* temp = nullptr;
	while (cap!= nullptr)
	{
		temp = cap;
		cap = cap->urmator;
		delete temp;
	}
}


int main()
{
	Nod* cap = nullptr;
	creeazaNod(&cap, 80);
	creeazaNod(&cap, 800);
	creeazaNod(&cap, 8000);
	creeazaNod(&cap, 80000);
	creeazaNod(&cap, 888888888);
	afiseazaLista(cap);
	elibereazaLista(cap);

	return 0;
}