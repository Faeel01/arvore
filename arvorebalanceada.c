#include <stdio.h>
#include <stdlib.h>

typedef struct registro {
    int id;
    char nome[50];
} Registro;

typedef struct no {
    Registro dado;
    struct no *esquerda;
    struct no *direita;
    int altura;
} No;


No *criarNo(Registro *valor) {
    No *novoNo = (No*)malloc(sizeof(No));
    if (novoNo == NULL) {
        printf("Erro: Falha na alocacao de memoria!\n");
        exit(1);
    }
    novoNo->dado = *valor;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    novoNo->altura = 0;
    return novoNo;
}


int altura(No *raiz) {
    if (raiz == NULL) return -1;
    return raiz->altura;
}

void atualizarAltura(No *raiz) {
    int altEsq = altura(raiz->esquerda);
    int altDir = altura(raiz->direita);
    raiz->altura = 1 + (altEsq > altDir ? altEsq : altDir);
}

int fatorBalanceamento(No *raiz) {
    if (raiz == NULL) return 0;
    return altura(raiz->esquerda) - altura(raiz->direita);
}

No *rotacaoDireita(No *raiz) {
    No *novaRaiz = raiz->esquerda;
    raiz->esquerda = novaRaiz->direita;
    novaRaiz->direita = raiz;
    atualizarAltura(raiz);
    atualizarAltura(novaRaiz);
    return novaRaiz;
}

No *rotacaoEsquerda(No *raiz) {
    No *novaRaiz = raiz->direita;
    raiz->direita = novaRaiz->esquerda;
    novaRaiz->esquerda = raiz;
    atualizarAltura(raiz);
    atualizarAltura(novaRaiz);
    return novaRaiz;
}

No *balancear(No *raiz) {
    if (raiz == NULL) return NULL;
    atualizarAltura(raiz);
    int fator = fatorBalanceamento(raiz);

    if (fator > 1) {
        if (fatorBalanceamento(raiz->esquerda) < 0) {
            raiz->esquerda = rotacaoEsquerda(raiz->esquerda);
        }
        return rotacaoDireita(raiz);
    }
    if (fator < -1) {
        if (fatorBalanceamento(raiz->direita) > 0) {
            raiz->direita = rotacaoDireita(raiz->direita);
        }
        return rotacaoEsquerda(raiz);
    }
    return raiz;
}

No *inserir(No *raiz, Registro *valor) {
   
    if (raiz == NULL) {
        return criarNo(valor);
    }
   
    if (valor->id < raiz->dado.id) {
        raiz->esquerda = inserir(raiz->esquerda, valor);
    } else if (valor->id > raiz->dado.id) {
        raiz->direita = inserir(raiz->direita, valor);
    }
    return balancear(raiz);
}

No *buscar(No *raiz, int valor) {
    if (raiz == NULL) {
        return NULL;
    }
    if (raiz->dado.id == valor) {
        return raiz;
    }
    if (valor < raiz->dado.id) {
        return buscar(raiz->esquerda, valor);
    } else {
        return buscar(raiz->direita, valor);
    }
}

void percursoEmOrdem(No *raiz) {
    if (raiz != NULL) {
        percursoEmOrdem(raiz->esquerda);
        printf("ID: %d | Nome: %s\n", raiz->dado.id, raiz->dado.nome);
        percursoEmOrdem(raiz->direita);
    }
}

void percursoPreOrdem(No *raiz) {
    if (raiz != NULL) {
        printf("ID: %d | Nome: %s\n", raiz->dado.id, raiz->dado.nome);
        percursoPreOrdem(raiz->esquerda);
        percursoPreOrdem(raiz->direita);
    }
}

void percursoPosOrdem(No *raiz) {
    if (raiz != NULL) {
        percursoPosOrdem(raiz->esquerda);
        percursoPosOrdem(raiz->direita);
        printf("ID: %d | Nome: %s\n", raiz->dado.id, raiz->dado.nome);
    }
}

No *encontrarMinimo(No *raiz) {
    while (raiz->esquerda != NULL) {
        raiz = raiz->esquerda;
    }
    return raiz;
}

No *remover(No *raiz, int valor) {
    if (raiz == NULL) return raiz;
    if (valor < raiz->dado.id) {
        raiz->esquerda = remover(raiz->esquerda, valor);
    } else if (valor > raiz->dado.id) {
        raiz->direita = remover(raiz->direita, valor);
    } else {
        
        if (raiz->esquerda == NULL && raiz->direita == NULL) {
            free(raiz);
            return NULL;
        }
       
        else if (raiz->esquerda == NULL) {
            No *temp = raiz->direita;
            free(raiz);
            return temp;
        } else if (raiz->direita == NULL) {
            No *temp = raiz->esquerda;
            free(raiz);
            return temp;
        }
        
        else {
            No *sucessor = encontrarMinimo(raiz->direita);
            raiz->dado = sucessor->dado;
            raiz->direita = remover(raiz->direita, sucessor->dado.id);
        }
    }
    return balancear(raiz);
}

int contarNos(No *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarNos(raiz->esquerda) + contarNos(raiz->direita);
}

void liberarArvore(No *raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz);
    }
}

void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void menu(void) {
    printf("\MENU\n");
    printf("1 - Inserir no\n");
    printf("2 - Buscar no\n");
    printf("3 - Remover no\n");
    printf("4 - Percurso em ordem\n");
    printf("5 - Percurso pre-ordem\n");
    printf("6 - Percurso pos-ordem\n");
    printf("7 - Altura da arvore\n");
    printf("8 - Contar nos\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    No *raiz = NULL;
    No *resultado;
    Registro valor;
    int opcao = -1;
    int id;
    int leitura;

    do {
        menu();
        leitura = scanf("%d", &opcao);
        if (leitura == EOF) break;
        if (leitura != 1) {
            limparEntrada();
            printf("Opcao invalida!\n");
            opcao = -1;
            continue;
        }
        limparEntrada();

        switch (opcao) {
            case 1:
                printf("Digite o ID: ");
                if (scanf("%d", &valor.id) != 1) {
                    limparEntrada();
                    printf("ID invalido!\n");
                    break;
                }
                limparEntrada();
                if (buscar(raiz, valor.id) != NULL) {
                    printf("ID ja cadastrado!\n");
                    break;
                }
                printf("Digite o nome: ");
                if (scanf("%49[^\n]", valor.nome) != 1) {
                    limparEntrada();
                    printf("Nome invalido!\n");
                    break;
                }
                limparEntrada();
                raiz = inserir(raiz, &valor);
                printf("No inserido com sucesso!\n");
                break;

            case 2:
                printf("Digite o ID para buscar: ");
                if (scanf("%d", &id) != 1) {
                    limparEntrada();
                    printf("ID invalido!\n");
                    break;
                }
                limparEntrada();
                resultado = buscar(raiz, id);
                if (resultado != NULL) {
                    printf("No encontrado!\n");
                    printf("ID: %d\n", resultado->dado.id);
                    printf("Nome: %s\n", resultado->dado.nome);
                } else {
                    printf("No nao encontrado!\n");
                }
                break;
          
            case 3:
                printf("Digite o ID para remover: ");
                if (scanf("%d", &id) != 1) {
                    limparEntrada();
                    printf("ID invalido!\n");
                    break;
                }
                limparEntrada();
                if (buscar(raiz, id) != NULL) {
                    raiz = remover(raiz, id);
                    printf("No removido com sucesso!\n");
                } else {
                    printf("No nao encontrado!\n");
                }
                break;

            case 4:
                printf("\nPercurso em ordem:\n");
                percursoEmOrdem(raiz);
                break;
            case 5:
                printf("\nPercurso pre-ordem:\n");
                percursoPreOrdem(raiz);
                break;
            case 6:
                printf("\nPercurso pos-ordem:\n");
                percursoPosOrdem(raiz);
                break;
            case 7:
                printf("Altura: %d\n", altura(raiz));
                break;
            case 8:
                printf("Total de nos: %d\n", contarNos(raiz));
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    liberarArvore(raiz);
    return 0;
}
