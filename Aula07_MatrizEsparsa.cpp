////////////////////////////////////////////////
// Programa que Implementa uma Matriz Esparsa //
////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

//////////////////////////////
// Declaracao de constantes //
//////////////////////////////

#define MODULO 3

///////////////////////////////////////
// Declaracao das estruturas dos nos //
///////////////////////////////////////

struct no {
	int numero;
	struct no *proximoNo;
};

struct diretor {
	int resto;
	struct no *proximoNo;
	struct diretor *proximoDiretor;
};

////////////////////////////////
// Funcao que cria um diretor //
////////////////////////////////

struct diretor *criarDiretor(struct diretor *cabeca, int resto) {
	struct diretor *novoDiretor = (struct diretor *) malloc
							      (sizeof(struct diretor));
	novoDiretor -> resto = resto;
	novoDiretor -> proximoNo = NULL;
	novoDiretor -> proximoDiretor = cabeca;
	return novoDiretor;
}

///////////////////////////////////
// Funcao que procura um diretor //
///////////////////////////////////

struct diretor *procurarDiretor(struct diretor *cabeca, int resto) {
	struct diretor *ponteiroDiretor = cabeca;
	
	while ((ponteiroDiretor != NULL) &&
		   (ponteiroDiretor -> resto != resto)) {
		ponteiroDiretor = ponteiroDiretor -> proximoDiretor;
		
	}
	
	return ponteiroDiretor;
}

///////////////////////////////////////
// Funcao que insere um no na matriz //
///////////////////////////////////////

struct diretor *inserir(struct diretor *cabeca, int numero) {
	// Procurar o diretor correto
	struct diretor *ponteiroDiretor =
					procurarDiretor(cabeca, (numero % MODULO));
	
	// Se nao for encontrado o diretor correto, tem de criar um novo
	if (ponteiroDiretor == NULL) {
		cabeca = criarDiretor(cabeca, (numero % MODULO));
		ponteiroDiretor = cabeca;
	}
	
	// Inserir o novoNo no diretor correto
	struct no *novoNo = (struct no *) malloc(sizeof(struct no));
	novoNo -> numero = numero;
	novoNo -> proximoNo = ponteiroDiretor -> proximoNo;
	ponteiroDiretor -> proximoNo = novoNo;
	
	return cabeca;
}

/////////////////////////////////////////
// Funcao que imprime a matriz esparsa //
/////////////////////////////////////////

void imprimir(struct diretor *cabeca) {
	struct diretor *ponteiroDiretor = cabeca;
	struct no *ponteiroNo = NULL;
	
	while (ponteiroDiretor != NULL) {
		printf("%d\t", ponteiroDiretor -> resto);
		ponteiroNo = ponteiroDiretor -> proximoNo;
		while (ponteiroNo != NULL) {
			printf("%d, ", ponteiroNo -> numero);
			ponteiroNo = ponteiroNo -> proximoNo;
		}
		printf("\n");
		ponteiroDiretor = ponteiroDiretor -> proximoDiretor;
	}
}

///////////////////////////////////////
// Funcao que remove um no da matriz //
///////////////////////////////////////

void remover(struct diretor *cabeca, int numero) {
	// Caso muito facil: matriz vazia
	if (cabeca == NULL) {
		return;
	}
	
	// Caso medio facil: nao foi encontrado diretor
	struct diretor *ponteiroDiretor =
					procurarDiretor(cabeca, (numero % MODULO));
	if (ponteiroDiretor == NULL) {
		return;
	}
	
	// Caso bastante facil: a lista do diretor esta vazia
	if (ponteiroDiretor -> proximoNo == NULL) {
		return;
	}
	
	// Caso pouco dificil: excluir o primeiro no da lista do diretor
	if (ponteiroDiretor -> proximoNo -> numero == numero) {
		struct no *excluir = ponteiroDiretor -> proximoNo;
		ponteiroDiretor -> proximoNo =
						ponteiroDiretor -> proximoNo -> proximoNo;
		free(excluir);
		return;
	}
	
	// Caso dificil: excluir um no no meio ou no final da lista do diretor
	struct no *anteriorNo = ponteiroDiretor -> proximoNo;
	while ((anteriorNo -> proximoNo != NULL) &&
		   (anteriorNo -> proximoNo -> numero != numero)) {
		anteriorNo = anteriorNo -> proximoNo;
	}
	if (anteriorNo -> proximoNo == NULL) {
		return;
	}
	struct no *excluir = anteriorNo -> proximoNo;
	anteriorNo -> proximoNo = anteriorNo -> proximoNo -> proximoNo;
	free(excluir);
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	struct diretor *matrizEsparsa = NULL;
	int i;
	
	for (i = 0 ; i < 50 ; i++) {
		matrizEsparsa = inserir(matrizEsparsa, i);
	}
	imprimir(matrizEsparsa);
	
	printf("======================================\n");
	
	for (i = 0 ; i < 10 ; i++) {
		remover(matrizEsparsa, i);
	}
	for (i = 40 ; i < 50 ; i++) {
		remover(matrizEsparsa, i);
	}
	imprimir(matrizEsparsa);	
}
