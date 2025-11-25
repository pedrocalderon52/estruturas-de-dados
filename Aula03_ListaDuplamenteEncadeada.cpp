/////////////////////////////////////////////////////////////
// Programa que Implementa uma Lista de Encadeamento Duplo //
/////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

///////////////////////////////////
// Declaração da estrutura do no //
///////////////////////////////////

struct no {
	int numero;
	struct no *anterior;
	struct no *proximo;
};

//////////////////////////////////////
// Funcao que insere um no na lista //
//////////////////////////////////////

struct no *inserir(struct no *cabeca, int numero) {
	// Criacao de um novo no
	struct no * novoNo = (struct no *) malloc(sizeof(struct no));
	novoNo -> numero = numero;
	novoNo -> anterior = NULL;
	novoNo -> proximo = NULL;
	
	// Caso facil: lista vazia
	if (cabeca == NULL) {
		cabeca = novoNo;
		return cabeca;
	}
	
	// Caso dificil: lista NAO vazia
	struct no *ultimo = cabeca;
	while (ultimo -> proximo != NULL) {
		ultimo = ultimo -> proximo;
	}
	ultimo -> proximo = novoNo;
	novoNo -> anterior = ultimo;
	
	return cabeca;
}

//////////////////////////////////////
// Funcao que remove um no da lista //
//////////////////////////////////////

struct no *remover(struct no *cabeca, int numero) {
	// Cenario muito facil: lista vazia
	if (cabeca == NULL) {
		return NULL;
	}
	
	// Cenario medio facil: excluir o primeiro da lista
	if (cabeca -> numero == numero) {
		struct no *excluir = cabeca;
		cabeca = cabeca -> proximo;
		if (cabeca != NULL) {
			cabeca -> anterior = NULL;
		}
		free(excluir);
		
		return cabeca;
	}
	
	// Cenario dificil: excluir no meio ou no final da lista
	struct no *excluir = cabeca;
	while ((excluir != NULL) && (excluir -> numero != numero)) {
		excluir = excluir -> proximo;
	}
	if (excluir != NULL) {
		excluir -> anterior -> proximo = excluir -> proximo;
		if (excluir -> proximo != NULL) { // Protecao do ultimo
			excluir -> proximo -> anterior = excluir -> anterior;
		}
	}
	
	return cabeca;
}

////////////////////////////////////////
// Funcao que imprime a lista na tela //
////////////////////////////////////////

void imprimir(struct no *cabeca) {
	struct no *ponteiro = cabeca;
	while (ponteiro != NULL) {
		printf("%d, ", ponteiro -> numero);
		ponteiro = ponteiro -> proximo;
	}
	printf("\n");
}

//////////////////////////////////////////
// Funcao que apresenta um menu na tela //
//////////////////////////////////////////

int menu() {
	int opcao;
	
	printf("+================+\n");
	printf("| Menu de Opcoes |\n");
	printf("+================+\n");
	printf("| 1 - Inserir    |\n");
	printf("| 2 - Remover    |\n");
	printf("| 3 - Imprimir   |\n");
	printf("| 4 - Sair       |\n");
	printf("| 5 - Explodir   |\n");
	printf("+================+\n");
	printf("Digite a sua opcao: ");
	scanf("%d", &opcao);
	
	return opcao;
}

int main() {
	struct no *cabeca = NULL;
	int opcao = 0;
	int numero = 0;
	
	while (opcao != 4) {
		opcao = menu();
		
		switch (opcao) {
			case 1:
				printf("Digite um numero: ");
				scanf("%d", &numero);
				cabeca = inserir(cabeca, numero);
				break;
			case 2:
				printf("Digite um numero: ");
				scanf("%d", &numero);
				cabeca = remover(cabeca, numero);
				break;
			case 3:
				imprimir(cabeca);
				break;
			case 5:
				for (numero = 0 ; numero < 1000000 ; numero++) {
					cabeca = inserir(cabeca, numero);
				}
				break;
		}
	}
}
