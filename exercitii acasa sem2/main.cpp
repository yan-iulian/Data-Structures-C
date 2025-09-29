#define _CRT_SECURE_NO_WARNINGS
#include <malloc.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>


 struct Masina{
	int anFabricatie;
	char* culoare;
	int nrInspectiiTehnice; //nr inspectiilor ptr a arata in vector daca au fost sau nu gasite probleme
	bool* probleme;
	
};

 typedef struct Masina Masina;

 Masina createMasina(int anF, const char* cul, int nr, bool* prob)
 {
	 Masina m;

	 m.anFabricatie = anF;
	 
	 m.culoare = malloc((strlen(cul) + 1) * sizeof(char));
	 strcpy(m.culoare, cul);

	 m.nrInspectiiTehnice = nr;

	 m.probleme = malloc(m.nrInspectiiTehnice * sizeof(bool));
	 for (int i = 0; i < m.nrInspectiiTehnice; i++)
		 m.probleme[i] = prob[i];

	 return m;
 }

 Masina* createPMasina(int anF, const char* cul, int nr, bool* prob) {
	 Masina* m = malloc(sizeof(Masina));
	 if (m!=NULL)
		{
			 (*m).anFabricatie = anF;

			 m->culoare = malloc((strlen(cul) + 1) * sizeof(char));
			 strcpy(m->culoare, cul);

			 m->nrInspectiiTehnice = nr;
			 if (m->nrInspectiiTehnice != 0)
			 {
				 m->probleme = malloc(m->nrInspectiiTehnice * sizeof(bool));
				 for (int i = 0; i < m->nrInspectiiTehnice; i++)
					 m->probleme[i] = prob[i];
			 }
			 else m->probleme = NULL;
		}

	 return m;

 }

 void afisareMasina(Masina m) {
	 printf("\nAnul de fabricatie este : %d ", m.anFabricatie);
	 printf("\nCuloarea masinii este : %s", m.culoare);
	 printf("\nNr de inspectii tehnice ale masinii: ", m.nrInspectiiTehnice);
	 printf("\nVectorul de probleme :");
	 for (int i = 0; i < m.nrInspectiiTehnice; i++)
		 printf("  %d\t", m.probleme[i]);
	 printf("\n");
 }

 void afisareMasina2(Masina* m) {
	 printf("\nAnul de fabricatie este : %d ", m->anFabricatie);
	 printf("\nCuloarea masinii este : %s", m->culoare);
	 printf("\nNr de inspectii tehnice ale masinii: ", m->nrInspectiiTehnice);
	 printf("\nVectorul de probleme :");
	 for (int i = 0; i < m->nrInspectiiTehnice; i++)
		 printf("  %d\t", m->probleme[i]);
 }

 void modificaCuloarea(Masina* m) {
	 char buffer[50];
	 printf("Introduceti noua culoare: ");
	 scanf("%s", buffer);
	 strcpy(m->culoare, buffer);
 }

 int main() {
	 
	 bool probleme[] = { 1,0,1,0,0,0,0,1,1 };

	 Masina masina1 = createMasina(2010, "Rosu", 3, probleme);
	 Masina masina2 = createMasina(2015, "Albastru", 4, probleme);
	 Masina* masina3 = createPMasina(2020, "Negru", 2, probleme);
	 Masina* masina4 = createPMasina(2018, "Alb", 4, probleme);
	 Masina* masina5 = createPMasina(2012, "Gri", 4, probleme);


	 
	 Masina vMasini[] = {masina1,masina2,*masina3};
	//afisareMasina(vMasini[2]);

	 //alocare memorie pentru un vector de obiecte de tip masina STATIC
	 Masina* vpMasina[] = { &masina1, &masina2,masina3 };


	 Masina masinatest = masina2;

	 Masina* ptr2 = &masina2;
	 afisareMasina2(ptr2);

	 //alocare memorie pentru un vector de obiecte de tip masina DINAMIC
	 Masina** vpMasina = malloc(sizeof(Masina) * 4);
	 vpMasina[1] = &masina1;
	 vpMasina[2] = masina3;
	 vpMasina[3] = &masina2;
	 vpMasina[0] = masina4;

	 




	 return 0;
 }