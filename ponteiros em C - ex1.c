#include <stdio.h>
#include <stdlib.h>
int main(){
	int myAge = 43;
	int* meuponteiro = &myAge;
	//ponteiro de referencia
	printf("%p", meuponteiro);
	//ponteiro de dereferencia
	
	printf("\n %d \n", *meuponteiro);
	
	
	
	
	
	return 0;
}
