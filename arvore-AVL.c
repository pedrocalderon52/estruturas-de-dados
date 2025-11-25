//programa que implementa uma árvore AVL

#include <stdio.h>
#include <stdlib.h>

//declaracao da estrutura do nó
struct no{
	int conteudo;
	struct no *esquerda;
	struct no *direita;
	int altura;	
};

//funcao de pegar altura do nó
int getAlturaNo(struct no *raiz){
	if (raiz == NULL){
		return 0;
	}
	return raiz -> altura;
}

//função de pegar o maior número entre 2

int maiorNumero(int num1, int num2){
	return (num1 > num2) ? num1 : num2;
}


//funcao de checar balanceamento (get)

int getBalanceamento(struct no *raiz){ // se positivo, a esquerda é maior, se negativo, a direita é maior
	if (raiz == NULL){
		return 0;
	}
	return (getAlturaNo(raiz -> esquerda) - getAlturaNo(raiz -> direita));
}

//funcoes de rotação

struct no *rotacaoADireita(struct no *raiz){
	struct no *aux = raiz-> esquerda;
	raiz -> esquerda = aux -> direita;
	aux -> direita = raiz;
	//corrigir alturas
	
	raiz -> altura = maiorNumero(getAlturaNo(raiz -> esquerda), getAlturaNo(raiz -> direita)) + 1; //esse +1 é a atualização da altura
	aux -> altura = maiorNumero(getAlturaNo(aux -> esquerda), getAlturaNo(aux -> direita)) + 1;
	return aux;
	
}

struct no *rotacaoAEsquerda(struct no *raiz){
	struct no *aux = raiz-> direita;
	raiz -> direita = aux -> esquerda;
	aux -> esquerda = raiz;
	//corrigir alturas
	
	raiz -> altura = maiorNumero(getAlturaNo(raiz -> esquerda), getAlturaNo(raiz -> direita)) + 1;
	aux -> altura = maiorNumero(getAlturaNo(aux -> esquerda), getAlturaNo(aux -> direita)) + 1;
	return aux;
	
}

struct no *duplaRotacaoAEsquerda(struct no *raiz){
	raiz -> esquerda = rotacaoAEsquerda(raiz -> esquerda);
	raiz = rotacaoADireita(raiz);
	return raiz;
}

struct no *duplaRotacaoADireita(struct no *raiz){
	raiz -> direita = rotacaoADireita(raiz -> direita);
	raiz = rotacaoAEsquerda(raiz);
	return raiz;
}


//funcao de inserção do nó

struct no *inserir(struct no *raiz, int num){
	//caso 1: arvore vazia
	if (raiz == NULL){
		raiz = (struct no*) malloc(sizeof(struct no));
		raiz -> conteudo = num;
		raiz -> direita = NULL;
		raiz -> esquerda = NULL;
		raiz -> altura = 1;
		
		return raiz;
	}
	
	//caso 2: arvore nao vazia
	
	if (num < raiz -> conteudo){
		raiz -> esquerda = inserir(raiz -> esquerda, num);
	} else {
		raiz -> direita = inserir(raiz -> direita, num);
	}
	
	/////////////////
	//balanceamento//
	/////////////////
	raiz -> altura = (maiorNumero(getAlturaNo(raiz -> esquerda), getAlturaNo(raiz -> direita)) + 1);
	
	//caso 1: arvore inclinada para a esquerda e quer-se inserir um numero na esquerda
	if ((getBalanceamento(raiz) > 1) && (num < raiz -> esquerda -> conteudo)){
		raiz = rotacaoADireita(raiz);
	}
	//caso 2: arvore inclinada para a direita e quer-se inserir um numero na direita
	if ((getBalanceamento(raiz) < -1) && (num > raiz -> direita -> conteudo)){
		raiz = rotacaoAEsquerda(raiz);
	}
	//caso 3: arvore inclinada para a esquerda e quer-se inserir um numero na direita
	if ((getBalanceamento(raiz) > 1) && (num > raiz -> esquerda -> conteudo)){
		raiz = duplaRotacaoAEsquerda(raiz);
	}
	//caso 4: arvore inclinada para a direita e quer-se inserir um numero na esquerda
	if ((getBalanceamento(raiz) < -1) && (num < raiz -> direita -> conteudo)){
		raiz = duplaRotacaoADireita(raiz);
	}

	return raiz;	
}

void navegacaoEmOrdem(struct no *raiz){
	if (raiz == NULL){
		return; //para
	}
	
	navegacaoEmOrdem(raiz -> esquerda);
	printf("%d, ", raiz -> conteudo);
	navegacaoEmOrdem(raiz -> direita);
	
}

void imprimirArvore(struct no *raiz, int indentacao){
	if (raiz == NULL){
		return;
	}
	int i=0;
	for (i=0;i<indentacao;i++){
		printf("-");
	}
	printf("%d \n", raiz -> conteudo);
	indentacao += 3;

	imprimirArvore(raiz -> esquerda, indentacao);
	imprimirArvore(raiz -> direita, indentacao);
	
}

int main(){
	int i;
	struct no *arvore = NULL;
	for (i=0;i<20;i++){
		arvore = inserir(arvore, i);
	}
	
	imprimirArvore(arvore, 0);
	printf("\n\n");
	navegacaoEmOrdem(arvore);
}
