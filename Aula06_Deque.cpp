//////////////////////////////////////
// Programa que Implementa um Deque //
//////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

///////////////////////////////////
// Declaracao da estrutura do no //
///////////////////////////////////

struct no {
	int numero;
	struct no *proximo;
};

struct deque {
	struct no *filaNormal;
	struct no *filaPreferencial;
};

/////////////////////////////////////
// Funcao que insere um no na fila //
/////////////////////////////////////

struct deque *entrar(struct deque *cabeca, bool tipo, int numero) {
	// Alocacao de memoria do novo no
	struct no *novoNo = (struct no *) malloc(sizeof(struct no));
	novoNo -> numero = numero;
	novoNo -> proximo = NULL;
	
	if (tipo) { // Verdadeiro para fila normal
		novoNo -> proximo = cabeca -> filaNormal;
		cabeca -> filaNormal = novoNo;
	} else {	// Falso para fila preferencial
		novoNo -> proximo = cabeca -> filaPreferencial;
		cabeca -> filaPreferencial = novoNo;
	}
	
	return cabeca;
}

/////////////////////////////////////
// Funcao que remove um no da fila //
/////////////////////////////////////

struct no *sair(struct no *fila) {
	// Cenario muito facil: fila vazia
	if (fila == NULL) {
		return NULL;
	}
	
	// Cenario medio facil: fila so tem um unico no
	if (fila -> proximo == NULL) {
		printf("%d\n", fila -> numero);
		free(fila);
		return NULL;
	}
	
	// Cenario dificil: fila tem mais de um no, procurar penultimo
	struct no *penultimo = fila;
	while (penultimo -> proximo -> proximo != NULL) {
		penultimo = penultimo -> proximo;
	}
	struct no *excluir = penultimo -> proximo;
	printf("%d\n", excluir -> numero);
	free(excluir);
	penultimo -> proximo = NULL;
	return fila;
}

//////////////////////////////////////
// Funcao que realiza o atendimento //
//////////////////////////////////////

void atender(struct deque *cabeca, int *contadorPreferencial) {
	// Cenario muito facil: ambas as filas estao vazias
	if ((cabeca -> filaNormal == NULL) &&
		(cabeca -> filaPreferencial == NULL)) {
		return;
	}
	
	// Cenario medio facil: so tem no na fila normal
	if (cabeca -> filaPreferencial == NULL) {
		cabeca -> filaNormal = sair(cabeca -> filaNormal);
		return;
	}
	
	// Cenario medio facil: so tem no na fila preferencial
	if (cabeca -> filaNormal == NULL) {
		cabeca -> filaPreferencial = sair(cabeca -> filaPreferencial);
		return;
	}
	
	// Cenario dificil: ambas as filas tem no
	if (*contadorPreferencial > 4) {
		cabeca -> filaNormal = sair(cabeca -> filaNormal);
		*contadorPreferencial = 0;
	} else {
		cabeca -> filaPreferencial = sair(cabeca -> filaPreferencial);
		(*contadorPreferencial)++;
	}
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	// Declaracao de variaveis
	int i = 0;
	int contadorPreferencial = 0;
	struct deque *cabeca = (struct deque *) malloc(
							sizeof(struct deque));
	cabeca -> filaNormal = NULL;
	cabeca -> filaPreferencial = NULL;

	// Inicializacao da aleatoriedade
	time_t t;
	srand(time(&t));
	
	// Processamento
	for (i = 0 ; i < 100 ; i++) {
		cabeca = entrar(cabeca, (rand() % 2), i);
	}
	for (i = 0 ; i < 100 ; i++) {
		atender(cabeca, &contadorPreferencial);
	}
}
