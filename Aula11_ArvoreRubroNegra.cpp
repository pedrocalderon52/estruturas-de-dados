////////////////////////////////////////////////////
// Programa que Implementa uma Arvore Rubro-Negra //
////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

///////////////////////////////////
// Declaracao da estrutura do no //
///////////////////////////////////

struct no {
	int numero;
	int cor; // 0: preto 	1: vermelho
	struct no *esquerda;
	struct no *direita;
};

////////////////////////////////////
// Funcao que informa a cor do no //
////////////////////////////////////

int ehVermelho(struct no *raiz) {
	if (raiz == NULL) {
		return 0;
	}
	return raiz -> cor;
}

/////////////////////////////////////
// Funcao que rotaciona a esquerda //
/////////////////////////////////////

struct no *rotacionarEsquerda(struct no *raiz) {
	// Alteracao dos ponteiros (pai vira filho)
	struct no *temp = raiz -> direita;
	raiz -> direita = temp -> esquerda;
	temp -> esquerda = raiz;
	// Alteracao das cores (pai atualiza a cor, filho vermelho)
	temp -> cor = raiz -> cor;
	raiz -> cor = 1;
	// Retorna o filho atualizado
	return temp;
}

/////////////////////////////////////
// Funcao que rotaciona a direita //
/////////////////////////////////////

struct no *rotacionarDireita(struct no *raiz) {
	// Alteracao dos ponteiros (pai vira filho)
	struct no *temp = raiz -> esquerda;
	raiz -> esquerda = temp -> direita;
	temp -> direita = raiz;
	// Alteracao das cores (pai atualiza a cor, filho vermelho)
	temp -> cor = raiz -> cor;
	raiz -> cor = 1;
	// Retorna o filho atualizado
	return temp;
}

////////////////////////////////
// Funcao que sobe o vermelho //
////////////////////////////////

void subirVermelho(struct no *raiz) {
	raiz -> cor = 1;
	raiz -> esquerda -> cor = 0;
	raiz -> direita -> cor = 0;
}

///////////////////////////////////////
// Funcao que insere um no na arvore //
///////////////////////////////////////

struct no *inserir(struct no *raiz, int numero) {
	// Caso facil: arvore vazia
	if (raiz == NULL) {
		raiz = (struct no *) malloc(sizeof(struct no));
		raiz -> numero = numero;
		raiz -> cor = 1;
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
	
	// Correcoes de balanceamento
	if ((! ehVermelho(raiz -> esquerda)) &&
		(ehVermelho(raiz -> direita))) {
		raiz = rotacionarEsquerda(raiz);
	}
	if ((ehVermelho(raiz -> esquerda)) &&
		(ehVermelho(raiz -> esquerda -> esquerda))) {
		raiz = rotacionarDireita(raiz);
	}
	if ((ehVermelho(raiz -> esquerda)) &&
		(ehVermelho(raiz -> direita))) {
		subirVermelho(raiz);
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
	
	int i;
	for (i = 0 ; i < indentacao ; i++) {
		printf("-");
	}
	printf("%d", raiz -> numero);
	if (raiz -> cor) {
		printf(" (V)\n");
	} else {
		printf(" (P)\n");
	}
	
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
