////////////////////////////////////////////////////////////////
// Programa que Implementa a Ordenacao Topologica em um Grafo //
////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//////////////////////////////////////
// Definicao de constantes do grafo //
//////////////////////////////////////

#define TAMANHO 711

/////////////////////////////////
// Funcao que constroi o grafo //
/////////////////////////////////

void construir(int grafo[TAMANHO][TAMANHO], int aleatorio) {
	// Declaracao de variaveis
	int i, j, adjacencia;
	
	// Inicializacao da estrutura
	for (i = 0 ; i < TAMANHO ; i++) {
		for (j = 0 ; j < TAMANHO ; j++) {
			grafo[i][j] = 0;
		}
	}
	
	// Construcao propriamente dita
	for (i = 0 ; i < TAMANHO ; i++) {
		for (j = 0 ; j < TAMANHO ; j++) {
			if (i == j) {
				continue;
			}
			
			if (aleatorio) {
				adjacencia = ((rand() % 20) == 1); // 5% de chance de vizi
			} else {
				printf("Digite <1> se %d leva a %d: ", i, j);
				scanf("%d", &adjacencia);
			}
			grafo[i][j] = adjacencia;
		}
	}
}

//////////////////////////////////////////////
// Funcao recursiva de ordenacao topologica //
//////////////////////////////////////////////

void ordenarTopologicoRecursivo(int grafo[TAMANHO][TAMANHO],
								int visitado[TAMANHO], int vertice) {
	int i;
	visitado[vertice] = 1;
	
	for (i = 0 ; i < TAMANHO ; i++) {
		if ((grafo[vertice][i]) && (! visitado[i])) {
			ordenarTopologicoRecursivo(grafo, visitado, i);
		}
	}
	
	printf("%d\t", vertice);
}

///////////////////////////////////////////////
// Funcao que realiza a ordenacao topologica //
///////////////////////////////////////////////

void ordenarTopologico(int grafo[TAMANHO][TAMANHO]) {
	int vertice;
	int visitado[TAMANHO];
	
	for (vertice = 0 ; vertice < TAMANHO ; vertice++) {
		visitado[vertice] = 0;
	}
	for (vertice = 0 ; vertice < TAMANHO ; vertice++) {
		if (! visitado[vertice]) {
			ordenarTopologicoRecursivo(grafo, visitado, vertice);
		}
	}
	printf("\n");
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	// Declaracao de variaveis
	int grafo[TAMANHO][TAMANHO];
	
	// Inicializacao da aleatoriedade
	time_t t;
	srand(time(&t));
	
	// Tratamento do grafo
	construir(grafo, 1);
	ordenarTopologico(grafo);
}
