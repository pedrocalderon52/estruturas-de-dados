#include <stdio.h>
#include <stdlib.h>
#define TAMANHO 20

struct no{
	int numero;
	struct no *esquerda;
	struct no *direita;
	int cor; //0 = preto e 1 = vermelho
	
};

struct no *inserir(struct no *raiz, int numero){
	if (raiz == NULL){
		raiz = (struct no *) malloc(sizeof(struct no));
		raiz -> numero = numero;
		raiz -> esquerda = NULL;
		raiz -> direita = NULL;
		raiz -> cor = 0;
		return raiz;
	}
	
	if (raiz -> numero > numero){
		raiz -> esquerda = inserir(raiz -> esquerda, numero);
	} else {
		raiz -> direita = inserir(raiz -> direita, numero);
	}
	
	return raiz;
}

int ehVermelho(struct no *raiz){
	if (raiz == NULL){
		return 0;
	}
	return raiz -> cor:
}



void navegacaoEmOrdem(struct no *raiz){
	if (raiz == NULL){
		return;
	}
	navegacaoEmOrdem(raiz -> esquerda);
	printf("%d, ", raiz -> numero);
	navegacaoEmOrdem(raiz -> direita);
}



int *bubblesort(int *vetor){
	int tamanho = sizeof(vetor) / sizeof(int);
	int aux, i;
	
	for (i=0;i<tamanho;i++){
		for (i=0;i < tamanho;i++){
			if (vetor[i] > vetor[i+1]){
				aux = vetor[i];
				vetor[i] = vetor[i+1];
				vetor[i+1] = aux;
			}
		}
	}
	return vetor;	
}



int main(){
	int vet [TAMANHO];
	int i;
	for(i=0;i<TAMANHO;i++){
		printf("Digite o item de indice %d: \n", i);
		scanf("%d", &vet[i]);
	}
	vet = bubblesort(vet);
			
		
	
}
