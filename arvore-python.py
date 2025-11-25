import random as r

class Node():
    def __init__(self, numero):
        self.numero = numero
        self.direita = None
        self.esquerda = None

def inserir_no(raiz, numero):
    if  raiz is None:
        raiz = Node(numero)
        return raiz
    else:
        if numero > raiz.numero:
            inserir_no(raiz.direita, numero)
        else:
            inserir_no(raiz.esquerda, numero)
    
    return raiz

def navegar_em_ordem(raiz):
    if raiz is None:
        return
    navegar_em_ordem(raiz.esquerda)
    print(f"{raiz.numero}, ")
    navegar_em_ordem(raiz.direita)


arvore = Node(7)
for _ in range(9):
    arvore = inserir_no(arvore, r.randint(1, 17))
navegar_em_ordem(arvore)

