//programa que implementa uma lista encadeada simples

//declaracao do struct nó

struct no{
	int valor;
	struct no *proximo;
};

struct no *inserir(struct no *cabeca, int valor){
	
	//declaracao do novo nó
	novoNo = (struct no *) malloc(sizeof(struct no));
	novoNo -> valor = valor;
	novoNo -> proximo = NULL;
	
	//caso 1: cabeça == nulo
	if (cabeca == NULL){
		return novoNo;
	}
	
}

