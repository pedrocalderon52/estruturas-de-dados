///////////////////////////////////////////////////
// Programa que Descobre um Percurso em um Grafo //
///////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//////////////////////////////
// Declaracao de constantes //
//////////////////////////////

const int QTD_VERTICES = 100;

/////////////////////////////////
// Funcao que constroi o grafo //
/////////////////////////////////

void construir(int grafo[QTD_VERTICES][QTD_VERTICES], int aleatorio) {
	// Declaracao de variaveis
	int i, j, adjacencia;
	
	// Inicializacao do grafo
	for (i = 0 ; i < QTD_VERTICES ; i++) {
		for (j = 0 ; j < QTD_VERTICES ; j++) {
			grafo[i][j] = 0;
		}
	}
	
	// Construcao propriamente dita
	for (i = 0 ; i < (QTD_VERTICES - 1) ; i++) {
		for (j = (i + 1) ; j < QTD_VERTICES ; j++) {
			if (aleatorio) {
				adjacencia = ((rand() % 5) == 1);
			} else {
				printf("Digite <1> se %d for vizinho de %d: ", i, j);
				scanf("%d", &adjacencia);
			}
			grafo[i][j] = adjacencia;
			grafo[j][i] = adjacencia;
		}
	}
}

//////////////////////////////////////////////////////
// Funcao recursiva que procura um caminho no grafo //
//////////////////////////////////////////////////////

int procurarPercursoRecursivo(int grafo[QTD_VERTICES][QTD_VERTICES],
							  int visitado[QTD_VERTICES],
							  int inicio,
							  int fim) {
	int vizinho = 0;
	int retorno = 0;
	
	if (inicio == fim) {
		return 1;
	}
	
	visitado[inicio] = 1;
	for (vizinho = 0 ; vizinho < QTD_VERTICES ; vizinho++) {
		if ((grafo[inicio][vizinho]) && (! visitado[vizinho])) {
			if (procurarPercursoRecursivo(grafo, visitado, vizinho, fim)) {
				retorno = 1;
				printf("%d <- ", vizinho);
				break;
			}
		}
	}

	return retorno;
}

//////////////////////////////////////////////////////////
// Funcao NAO recursiva que procura um caminho no grafo //
//////////////////////////////////////////////////////////

int procurarPercurso(int grafo[QTD_VERTICES][QTD_VERTICES],
					 int inicio,
					 int fim) {
	int i = 0;
	int visitado[QTD_VERTICES];
	int encontrei = 0;
	
	for (i = 0 ; i < QTD_VERTICES ; i++) {
		visitado[i] = 0;
	}
	
	encontrei = procurarPercursoRecursivo(grafo, visitado, inicio, fim);
	if (encontrei) {
		printf("%d\n", inicio);
	}
	
	return encontrei;
}

//////////////////////////////////////////////
// Funcao principal de execucao do programa //
//////////////////////////////////////////////

int main() {
	// Declaracao de variaveis
	int grafo[QTD_VERTICES][QTD_VERTICES];
	int inicio = 0;
	int fim = 0;
	
	// Inicializacao da aleatoriedade
	time_t t;
	srand(time(&t));
	
	// Construcao do grafo
	construir(grafo, 1);
	
	// Procura de caminho
	while (1) {
		printf("Digite o inicio: ");
		scanf("%d", &inicio);
		
		printf("Digite o fim: ");
		scanf("%d", &fim);
		
		procurarPercurso(grafo, inicio, fim);
		printf("\n");
	}
}
