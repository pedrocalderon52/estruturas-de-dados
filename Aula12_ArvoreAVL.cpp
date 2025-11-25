////////////////////////////////////////////
// Programa que Implementa uma Arvore AVL //
////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

///////////////////////////////////
// Declaracao da estrutura do no //
///////////////////////////////////

struct no {
	int numero;
	int altura;
	struct no *esquerda;
	struct no *direita;
};

///////////////////////////////////////////
// Funcao que recupera a altura de um no //
///////////////////////////////////////////

int getAlturaDoNo(struct no *raiz) {
	if (raiz == NULL) {
		return 0;
	}
	return raiz -> altura;
}

//////////////////////////////////////////////////////
// Funcao que recebe dois numeros e retorna o maior //
//////////////////////////////////////////////////////

int getMaximoEntreDoisNumeros(int a, int b) {
	return (a > b) ? a : b;
}

/////////////////////////////////////////////
// Funcao que recupera o balanco da arvore //
/////////////////////////////////////////////

int getBalanco(struct no *raiz) {
	if (raiz == NULL) {
		return 0;
	}
	return (getAlturaDoNo(raiz -> esquerda) -
			getAlturaDoNo(raiz -> direita));
}

/////////////////////////////////////////////
// Funcao que executa a rotacao a esquerda //
/////////////////////////////////////////////

struct no *rotacionarEsquerda(struct no *pai) {
	// Correcao dos ponteiros
	struct no *filho = pai -> direita;
	pai -> direita = filho -> esquerda;
	filho -> esquerda = pai;
	// Correcao das alturas
	pai -> altura = (getMaximoEntreDoisNumeros(
					 getAlturaDoNo(pai -> esquerda),
					 getAlturaDoNo(pai -> direita)) + 1);
	filho -> altura = (getMaximoEntreDoisNumeros(
					   getAlturaDoNo(filho -> esquerda),
					   getAlturaDoNo(filho -> direita)) + 1);
	// Retorno
	return filho;
}

////////////////////////////////////////////
// Funcao que executa a rotacao a direita //
////////////////////////////////////////////

struct no *rotacionarDireita(struct no *pai) {
	// Correcao dos ponteiros
	struct no *filho = pai -> esquerda;
	pai -> esquerda = filho -> direita;
	filho -> direita = pai;
	// Correcao das alturas
	pai -> altura = (getMaximoEntreDoisNumeros(
					 getAlturaDoNo(pai -> esquerda),
					 getAlturaDoNo(pai -> direita)) + 1);
	filho -> altura = (getMaximoEntreDoisNumeros(
					   getAlturaDoNo(filho -> esquerda),
					   getAlturaDoNo(filho -> direita)) + 1);
	// Retorno
	return filho;
}

///////////////////////////////////////
// Funcao que insere um no na arvore //
///////////////////////////////////////

struct no *inserir(struct no *raiz, int numero) {
	// Caso facil: arvore vazia
	if (raiz == NULL) {
		raiz = (struct no *) malloc(sizeof(struct no));
		raiz -> numero = numero;
		raiz -> altura = 1;
		raiz -> esquerda = NULL;
		raiz -> direita = NULL;
		return raiz;
	}
	
	// Caso dificil: arvore NAO vazia
	if (raiz -> numero > numero) {
		raiz -> esquerda = inserir(raiz -> esquerda, numero);
	} else {
		raiz -> direita = inserir(raiz -> direita, numero);
	}
	
	// Balanceamento
	raiz -> altura = (1 + getMaximoEntreDoisNumeros(
						  getAlturaDoNo(raiz -> esquerda),
						  getAlturaDoNo(raiz -> direita)));
	
	int balanco = getBalanco(raiz);
	
	// Estou inclinado a esquerda, e quero inserir um numero menor
	if ((balanco > 1) && (numero < raiz -> esquerda -> numero)) {
		raiz = rotacionarDireita(raiz);
	}
	// Estou inclinado a direita, e quero inserir um numero maior
	if ((balanco < -1) && (numero > raiz -> direita -> numero)) {
		raiz = rotacionarEsquerda(raiz);
	}
	// Estou inclinado a esquerda, e quero inserir um numero maior
	if ((balanco > 1) && (numero > raiz -> esquerda -> numero)) {
		raiz -> esquerda = rotacionarEsquerda(raiz -> esquerda);
		raiz = rotacionarDireita(raiz);
	}
	// Estou inclinado a direita, e quero inserir um numero menor
	if ((balanco < -1) && (numero < raiz -> direita -> numero)) {
		raiz -> direita = rotacionarDireita(raiz -> direita);
		raiz = rotacionarEsquerda(raiz);
	}
	
	return raiz;
}

/////////////////////////////////
// Funcao que imprime a arvore //
/////////////////////////////////

void imprimir(struct no *raiz, int indentacao) {
	if (raiz == NULL) {
		return;
	}
	
	int i = 0;
	for (i = 0 ; i < indentacao ; i++) {
		printf("-");
	}
	printf("%d\n", raiz -> numero);
	
	indentacao += 3;
	imprimir(raiz -> esquerda, indentacao);
	imprimir(raiz -> direita, indentacao);
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	struct no *arvore = NULL;
	int i = 0;
	
	for (i = 0 ; i < 1000000000 ; i++) {
		arvore = inserir(arvore, i);
	}
	
	imprimir(arvore, 0);
}
