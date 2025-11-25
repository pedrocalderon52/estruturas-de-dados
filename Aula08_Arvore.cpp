///////////////////////////////////////////////////
// Programa que Implementa uma Arvore de Ordem 5 //
///////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

///////////////////////////////////
// Declaracao da estrutura do no //
///////////////////////////////////

struct no {
	int numero;
	struct no *filho1;
	struct no *filho2;
	struct no *filho3;
	struct no *filho4;
	struct no *filho5;
};

///////////////////////////////////////
// Funcao que insere um no na arvore //
///////////////////////////////////////

struct no *inserir(struct no *raiz, int numero) {
	// Caso facil: arvore vazia
	if (raiz == NULL) {
		raiz = (struct no *) malloc(sizeof(struct no ));
		raiz -> numero = numero;
		raiz -> filho1 = NULL;
		raiz -> filho2 = NULL;
		raiz -> filho3 = NULL;
		raiz -> filho4 = NULL;
		raiz -> filho5 = NULL;
		
		return raiz;
	}
	
	// Caso dificil: arvore NAO vazia
	int sorteio = (1 + (rand() % 5));
	
	switch (sorteio) {
		case 1:
			raiz -> filho1 = inserir(raiz -> filho1, numero);
			break;
		case 2:
			raiz -> filho2 = inserir(raiz -> filho2, numero);
			break;
		case 3:
			raiz -> filho3 = inserir(raiz -> filho3, numero);
			break;
		case 4:
			raiz -> filho4 = inserir(raiz -> filho4, numero);
			break;
		case 5:
			raiz -> filho5 = inserir(raiz -> filho5, numero);
			break;
	}
	
	return raiz;
}

////////////////////////////////
// Funcao que navega a arvore //
////////////////////////////////

void navegar(struct no *raiz, char *indentacao, char *filho) {
	if (raiz == NULL) {
		return;
	}
	
	printf("%s%d%s\n", indentacao, raiz -> numero, filho);
	
	char *novaIndentacao = (char *) malloc(1024 * sizeof(char));
	strcpy(novaIndentacao, "---");
	strcat(novaIndentacao, indentacao);
	
	char *novoFilho = (char *) malloc(5 * sizeof(char));
	strcpy(novoFilho, " (F1)");
	navegar(raiz -> filho1, novaIndentacao, novoFilho);
	strcpy(novoFilho, " (F2)");
	navegar(raiz -> filho2, novaIndentacao, novoFilho);
	strcpy(novoFilho, " (F3)");
	navegar(raiz -> filho3, novaIndentacao, novoFilho);
	strcpy(novoFilho, " (F4)");
	navegar(raiz -> filho4, novaIndentacao, novoFilho);
	strcpy(novoFilho, " (F5)");
	navegar(raiz -> filho5, novaIndentacao, novoFilho);
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	struct no *raiz = NULL;
	int i = 0;
	
	time_t t;
	srand(time(&t));
	
	for (i = 0 ; i < 1000000000 ; i++) {
		raiz = inserir(raiz, i);
	}
	char *indentacao = (char *) malloc(1024 * sizeof(char));
	strcpy(indentacao, "");
	char *filho = (char *) malloc(5 * sizeof(char));
	strcpy(filho, "");
	navegar(raiz, indentacao, filho);
}
