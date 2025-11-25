//////////////////////////////////////
// Programa que Implementa um Grafo //
//////////////////////////////////////

#include <stdio.h>

//////////////////////////////
// Declaracao de constantes //
//////////////////////////////

#define TAMANHO 5

////////////////////////////////////
// Funcao que inicializa um grafo //
////////////////////////////////////

void inicializar(int grafo[TAMANHO][TAMANHO]) {
	int i, j;
	for (i = 0 ; i < TAMANHO ; i++) {
		for (j = 0 ; j < TAMANHO ; j++) {
			grafo[i][j] = 0;
		}
	}
}

/////////////////////////////////
// Funcao que constroi o grafo //
/////////////////////////////////

void construir(int grafo[TAMANHO][TAMANHO]) {
	int i, j, adjacencia;
	for (i = 0 ; i < (TAMANHO - 1); i++) {	// do primeiro ao penultimo
		for (j = (i + 1) ; j < TAMANHO ; j++) { // do proximo ao ultimo
			printf("Digite <1> se %d for adjacente a %d: ", i, j);
			scanf("%d", &adjacencia);
			grafo[i][j] = adjacencia;
			grafo[j][i] = adjacencia;
		}
	}
}

////////////////////////////////
// Funcao que imprime o grafo //
////////////////////////////////

void imprimir(int grafo[TAMANHO][TAMANHO]) {
	int i, j;
	printf("===============================\n");
	printf("Vertice\t\tVizinhanca\n");
	for (i = 0 ; i < TAMANHO ; i++) {
		printf("%d\t\t", i);
		for (j = 0 ; j < TAMANHO ; j++) {
			if (grafo[i][j]) {
				printf("%d, ", j);
			}
		}
		printf("\n");
	}
	printf("===============================\n");
}

////////////////////////////////////////////////
// Funcao que descobre o vertice mais popular //
////////////////////////////////////////////////

void encontrarMaiorGrau(int grafo[TAMANHO][TAMANHO]) {
	int i, j, maiorGrau, contador, popular;
	maiorGrau = 0;
	for (i = 0 ; i < TAMANHO ; i++) {
		contador = 0;
		for (j = 0 ; j < TAMANHO ; j++) {
			if (grafo[i][j]) {
				contador++;
			}
		}
		if (contador > maiorGrau) {
			popular = i;
			maiorGrau = contador;
		}
	}
	printf("O vertice mais popular e: %d\n", popular);
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	int grafo[TAMANHO][TAMANHO];
	
	inicializar(grafo);
	construir(grafo);
	imprimir(grafo);
	encontrarMaiorGrau(grafo);
}
