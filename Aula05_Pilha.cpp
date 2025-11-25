///////////////////////////////////////
// Programa que Implementa uma Pilha //
///////////////////////////////////////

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
// Funcao que insere um no na pilha //
//////////////////////////////////////

void push(struct no **pilha, int numero) {
	struct no *novoNo = (struct no *) malloc(sizeof(struct no));
	novoNo -> numero = numero;
	novoNo -> proximo = *pilha;
	*pilha = novoNo;
}

//////////////////////////////////////
// Funcao que remove um no da pilha //
//////////////////////////////////////

void pop(struct no **pilha) {
	if (*pilha == NULL) {
		return;
	}
	
	struct no *excluir = *pilha;
	*pilha = (*pilha) -> proximo;
	printf("%d\n", excluir -> numero);
	free(excluir);
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	struct no *pilha = NULL;
	int i = 0;
	
	for (i = 0 ; i < 500000000 ; i++) {
		push(&pilha, i);
	}
	
	for (i = 0 ; i < 10 ; i++) {
		pop(&pilha);
	}
}
