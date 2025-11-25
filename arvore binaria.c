#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

struct no{
	int numero;
	struct no *direita;
	struct no *esquerda;
};

struct no *inserir(struct no *raiz, int numero){
	//caso 1: arvore vazia
	if (raiz == NULL){
		raiz = (struct no *) malloc(sizeof(struct no));
		raiz -> numero = numero;
		raiz -> esquerda = NULL;
		raiz -> direita = NULL;
		return raiz;
	}
	
	int sorteio = (rand() % 2);
	if (sorteio){
		raiz -> esquerda = inserir(raiz -> esquerda, numero);
	}
	else {
		raiz -> direita = inserir(raiz -> direita, numero);
	}
	
	return raiz;
};

void navegacaoPreOrdem(struct no *raiz){
	if (raiz == NULL){
		return;
	}
	
	printf("%d, ", raiz -> numero);
	navegacaoPreOrdem(raiz -> esquerda);
	navegacaoPreOrdem(raiz -> direita);
}

void navegacaoEmOrdem(struct no *raiz){
	if (raiz == NULL){
		return;
	}
	
	navegacaoEmOrdem(raiz -> esquerda);
	printf("%d, ", raiz -> numero);
	navegacaoEmOrdem(raiz -> direita);
}

void navegacaoPosOrdem(struct no *raiz){
	if (raiz == NULL){
		return;
	}
	
	navegacaoPosOrdem(raiz -> esquerda);
	navegacaoPosOrdem(raiz -> direita);
	printf("%d, ", raiz -> numero);
}

int main(){
	
	setlocale(LC_ALL, "Portuguese");
	struct no* arvore = NULL;
	int i;
	
	time_t t;
	srand(time(&t));
	
	for (i=0;i<10;i++){
		arvore = inserir(arvore, i);
	}
	
	printf("\nNavegação pré-ordem: ");
	navegacaoPreOrdem(arvore);
	printf("\nNavegação Em-ordem: ");
	navegacaoEmOrdem(arvore);
	printf("\nNavegação Pós-ordem: ");
	navegacaoPosOrdem(arvore);
	
	
	
}

