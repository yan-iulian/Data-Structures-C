#include <stdio.h>
#include <malloc.h>

void modify(int **x)
{
	**x = 10;
}

int main()
{
	/*int *x=malloc(sizeof(int));
	*x = 1;
	printf("x e : %d\n", *x);
	modify(&x);
	printf("x e : %d ", *x);
	free(x);
	return 0;*/


	int* a = malloc(sizeof(int));
	printf(" Adresa heap: %p \nAdresa stack: %d", a,&a);

	int** b =& a;
	printf("\nAdresa heap: %p\nAdrsa stack:%d", b, &b);

	
		
}