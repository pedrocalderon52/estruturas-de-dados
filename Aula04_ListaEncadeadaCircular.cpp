////////////////////////////////////////////////////////////////
// Programa que Implementa uma Lista de Encadeamento Circular //
////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

///////////////////////////////////
// Declaracao da estrutura do no //
///////////////////////////////////

struct no {
	int numero;
	struct no *proximo;
};

//////////////////////////////////////
// Funcao que insere um no na lista //
//////////////////////////////////////

struct no *inserir(struct no *cabeca, int numero) {
	// Alocacao do novo no
	struct no *novoNo = (struct no *) malloc(sizeof(struct no));
	novoNo -> numero = numero;
	novoNo -> proximo = NULL;
	
	// Caso facil: lista vazia
	if (cabeca == NULL) {
		cabeca = novoNo;
		cabeca -> proximo = cabeca;
		return cabeca;
	}
	
	// Caso dificil: lista NAO vazia
	struct no *ultimo = cabeca;
	while (ultimo -> proximo != cabeca) {
		ultimo = ultimo -> proximo;
	}
	novoNo -> proximo = cabeca;
	cabeca = novoNo;
	ultimo -> proximo = cabeca;
	
	return cabeca;
}

//////////////////////////////////////
// Funcao que remove um no da lista //
//////////////////////////////////////

struct no *remover(struct no *cabeca, int numero) {
	// Caso muito facil (1): lista vazia
	if (cabeca == NULL) {
		return NULL;
	}
	
	// Caso facil (2): excluir o unico no
	if ((cabeca -> proximo == cabeca) &&
		(cabeca -> numero == numero)) {
		free(cabeca);
		return NULL;
	}
	
	// Caso dificil (3): excluir o primeiro
	if (cabeca -> numero == numero) {
		struct no *ultimo = cabeca;
		while (ultimo -> proximo != cabeca) {
			ultimo = ultimo -> proximo;
		}
		cabeca = cabeca -> proximo;
		free(ultimo -> proximo);
		ultimo -> proximo = cabeca;
		return cabeca;
	}
	
	// Casos muito dificeis (4, 5, 6): nao achei ou excluir no meio 
	//								   ou no final
	struct no *ponteiro = cabeca;
	while ((ponteiro -> proximo != cabeca) &&
		   (ponteiro -> proximo -> numero != numero)) {
		ponteiro = ponteiro -> proximo;
	}
	if (ponteiro -> proximo == cabeca) { // (4)
		return cabeca;
	}
	struct no *excluir = ponteiro -> proximo; // (5, 6)
	ponteiro -> proximo = ponteiro -> proximo -> proximo;
	free(excluir);
	return cabeca;
}

////////////////////////////////////////
// Funcao que imprime a lista na tela //
////////////////////////////////////////

void imprimir(struct no *cabeca) {
	if (cabeca == NULL) {
		return;
	}
	
	struct no *ponteiro = cabeca;
	do {
		printf("%d\n", ponteiro -> numero);
		ponteiro = ponteiro -> proximo;
	} while (ponteiro != cabeca);
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	struct no *cabeca = NULL;
	int i = 0;
	
	for (i = 0 ; i < 5 ; i++) {
		cabeca = inserir(cabeca, i);
	}
	imprimir(cabeca);
	cabeca = remover(cabeca, 0);
	cabeca = remover(cabeca, 2);
	cabeca = remover(cabeca, 4);
	cabeca = remover(cabeca, 100);
	printf("========\n");
	imprimir(cabeca);
}
