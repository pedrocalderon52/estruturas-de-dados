/////////////////////////////////////////////////////////
// Programa que Implementa uma Arvore Binaria de Busca //
/////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

///////////////////////////////////
// Declaracao da estrutura do no //
///////////////////////////////////

struct no {
	int numero;
	struct no *esquerda;
	struct no *direita;
};

///////////////////////////////////////
// Funcao que insere um no na arvore //
///////////////////////////////////////

struct no *inserir(struct no *raiz, int numero) {
	// Cenario facil: arvore vazia
	if (raiz == NULL) {
		raiz = (struct no *) malloc(sizeof(struct no));
		raiz -> numero = numero;
		raiz -> esquerda = NULL;
		raiz -> direita = NULL;
		return raiz;
	}
	
	// Cenario dificil: arvore NAO vazia
	if (raiz -> numero > numero) {
		raiz -> esquerda = inserir(raiz -> esquerda, numero);
	} else {
		raiz -> direita = inserir(raiz -> direita, numero);
	}
	return raiz;
}

////////////////////////////////////////
// Funcao que procura um no na arvore //
////////////////////////////////////////

void procurar(struct no *raiz, int numero) {
	// Cenario muito facil: arvore vazia
	if (raiz == NULL) {
		printf("Se fodeu !!! Nao achei !!!\n");
		return;
	}
	
	// Cenario facil: achei na raiz
	if (raiz -> numero == numero) {
		printf("Parabens !!!! Achei !!!!\n");
		return;
	}
	
	// Cenario dificil: NAO achei na raiz, continuar procurando
	if (raiz -> numero > numero) {
		procurar(raiz -> esquerda, numero);
	} else {
		procurar(raiz -> direita, numero);
	}
}

///////////////////////////////////////////
// Funcao que navega uma arvore EM-ORDEM //
///////////////////////////////////////////

void navegarEmOrdem(struct no *raiz) {
	if (raiz == NULL) {
		return;
	}
	
	navegarEmOrdem(raiz -> esquerda);
	printf("%d, ", raiz -> numero);
	navegarEmOrdem(raiz -> direita);
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	// Declaracao de variaveis
	struct no *arvore = NULL;
	int i = 0;
	int TAMANHO = 220000000;
	
	// Inicializacao da aleatoriedade
	time_t t;
	srand(time(&t));
	
	// Construcao da arvore
	for (i = 0 ; i < TAMANHO ; i++) {
		arvore = inserir(arvore, (9999 * rand()) % TAMANHO);
	}
	
	// Ordenacao dos numeros
	navegarEmOrdem(arvore);
	printf("\n");
	
	// Pesquisas
	while (1) {
		printf("Digite um numero: ");
		scanf("%d", &i);
		procurar(arvore, i);
	}
}
