//////////////////////////////////////
// Programa que Implementa uma Fila //
//////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

///////////////////////////////////
// Declaracao da estrutura do no //
///////////////////////////////////

struct no {
	int numero;
	struct no *proximo;
};

/////////////////////////////////////
// Funcao que insere um no na fila //
/////////////////////////////////////

struct no *entrar(struct no *fila, int numero) {
	struct no *novoNo = (struct no *) malloc(sizeof(struct no));
	novoNo -> numero = numero;
	novoNo -> proximo = fila;
	return novoNo;
}

/////////////////////////////////////
// Funcao que remove um no da fila //
/////////////////////////////////////

struct no *sair(struct no *fila) {
	// Cenario muito facil: lista vazia
	if (fila == NULL) {
		return NULL;
	}

	// Cenario medio facil: lista so tem um unico no	
	if (fila -> proximo == NULL) {
		printf("%d\n", fila -> numero);
		free(fila);
		return NULL;
	}
	
	// Cenario dificil: lista com mais de um no, procurar penultimo
	struct no *penultimo = fila;
	while (penultimo -> proximo -> proximo != NULL) {
		penultimo = penultimo -> proximo;
	}
	printf("%d\n", penultimo -> proximo -> numero);
	free(penultimo -> proximo);
	penultimo -> proximo = NULL;
	return fila;
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	struct no *fila = NULL;
	int i = 0;
	
	for (i = 0 ; i < 500000000 ; i++) {
		fila = entrar(fila, i);
	}
	
	for (i = 0 ; i < 10 ; i++) {
		fila = sair(fila);
	}
}
