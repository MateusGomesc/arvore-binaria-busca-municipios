#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "AVLMunicipio.h"

struct node{
    struct Municipio dados;
    int altura;
    struct node* esq;
    struct node* dir;
};

// Criacao
AVLMunicipio* criaAVLMunicipio(){
    AVLMunicipio* root = (AVLMunicipio*) malloc(sizeof(AVLMunicipio));
    if(root != NULL)
        *root = NULL;
    return root;
}

// Liberacao da memoria
void liberaNodeAVL(struct node* node){
    if(node == NULL) return;
    liberaNodeAVL(node->esq);
    liberaNodeAVL(node->dir);
    free(node);
    node = NULL;
}

void liberaAVLMunicipio(AVLMunicipio* root){
    if(root == NULL) return;
    liberaNodeAVL(*root);
    free(root);
}

// Funcoes auxiliares

int alturaNode(struct node* node){
    if(node == NULL) return -1;
    else return node->altura;
}

int fatorBalanceamentoNode(struct node* node){
    return labs(alturaNode(node->esq) - alturaNode(node->dir));
}

int maior(int x, int y){
    if(x > y)
        return x;
    else
        return y;
}

// Rotacoes

void rotacaoLL(AVLMunicipio* root){
    struct node* node;
    node = (*root)->esq;
    (*root)->esq = node->dir;
    node->dir = *root;
    (*root)->altura = maior(alturaNode((*root)->esq), alturaNode((*root)->dir)) + 1;
    *root = node;
}

void rotacaoRR(AVLMunicipio* root){
    struct node* node;
    node = (*root)->dir;
    (*root)->dir = node->esq;
    node->esq = *root;
    (*root)->altura = maior(alturaNode((*root)->esq), alturaNode((*root)->dir)) + 1;
    *root = node;
}

void rotacaoLR(AVLMunicipio* root){
    rotacaoRR(&(*root)->esq);
    rotacaoLL(root);
}

void rotacaoRL(AVLMunicipio* root){
    rotacaoLL(&(*root)->dir);
    rotacaoRR(root);
}

// Insercao
int carregarMunicipiosAVL(char* arquivo, AVLMunicipio* root){
    FILE* file = fopen(arquivo, "r");
    int cont = 0;

    if(file == NULL){
        printf("Erro ao carregar o arquivo de municipios na árvore AVL!\n");
        exit(1);
    }
    fseek(file, 0, SEEK_SET);

    char linha[200];
    fgets(linha, sizeof(linha), file); // Pulando linha de cabecalho
    while(fgets(linha, sizeof(linha), file)){
        struct Municipio m;

        strcpy(m.nome, strtok(linha, ";"));
        m.area = atof(strtok(NULL, ";"));
        m.populacao = atoi(strtok(NULL, ";"));

        if(insereAVLMunicipio(root, m))
            cont++;
    }

    fclose(file);
    return cont;
}

int insereAVLMunicipio(AVLMunicipio* root, struct Municipio municipio){
    // Caso invalido
    if(root == NULL) return 0;

    int res = 0;

    // Caso arvore vazia ou no folha
    if(*root == NULL){
        struct node* novo;
        novo = (struct node*) malloc(sizeof(struct node));
        if(novo == NULL) return 0;
        novo->dados = municipio;
        novo->altura = 0;
        novo->esq = NULL;
        novo->dir = NULL;
        *root = novo;
        return 1;
    }

    // Andando na arvore
    struct node* atual = *root;
    if(strcmp(atual->dados.nome, municipio.nome) > 0){
        if((res = insereAVLMunicipio(&(*root)->esq, municipio)) == 1){
            if(fatorBalanceamentoNode(atual) >= 2){
                if(strcmp((*root)->esq->dados.nome, municipio.nome) > 0)
                    rotacaoLL(root);
                else
                    rotacaoLR(root);
            }
        }
    }
    else{
        if(strcmp(atual->dados.nome, municipio.nome) < 0){
            if((res = insereAVLMunicipio(&(*root)->dir, municipio)) == 1){
                if(fatorBalanceamentoNode(atual) >= 2){
                    if(strcmp((*root)->dir->dados.nome, municipio.nome) < 0)
                        rotacaoRR(root);
                    else
                        rotacaoRL(root);
                }
            }
        }
        else{
            printf("Valor duplicado!\n");
            return 0;
        }
    }
    atual->altura = maior(alturaNode(atual->esq), alturaNode(atual->dir)) + 1;
    return res;
}

// Remocao
struct node* procuraMenor(struct node* atual){
    struct node* node1 = atual;
    struct node* node2 = atual->esq;
    while(node2 != NULL){
        node1 = node2;
        node2 = node2->esq;
    }
    return node1;
}

int removeAVLMunicipio(AVLMunicipio* root, char* nome){
    // Caso invalido
    if(root == NULL) return 0;

    // Caso arvore vazia
    if(*root == NULL){
        printf("Valor não existe!\n");
        return 0;
    }

    int res;

    // Andando na arvore
    if(strcmp((*root)->dados.nome, nome) > 0){
        if((res = removeAVLMunicipio(&(*root)->esq, nome)) == 1){
            if(fatorBalanceamentoNode(*root) >= 2){
                if(alturaNode((*root)->dir->esq) <= alturaNode((*root)->dir->dir))
                    rotacaoRR(root);
                else
                    rotacaoRL(root);
            }
        }
    }

    if(strcmp((*root)->dados.nome, nome) < 0){
        if((res = removeAVLMunicipio(&(*root)->dir, nome)) == 1){
            if(fatorBalanceamentoNode(*root) >= 2){
                if(alturaNode((*root)->esq->dir) <= alturaNode((*root)->esq->esq))
                    rotacaoLL(root);
                else
                    rotacaoRL(root);
            }
        }
    }

    if(strcmp((*root)->dados.nome, nome) == 0){
        // Caso no folha ou 1 filho
        if(((*root)->esq == NULL || (*root)->dir == NULL)){
            struct node* oldNode = *root;
            if((*root)->esq != NULL)
                *root = (*root)->esq;
            else
                *root = (*root)->dir;
            free(oldNode);
        }
        else{ // Caso 2 filhos
            struct node* temp = procuraMenor((*root)->dir);
            (*root)->dados = temp->dados;
            removeAVLMunicipio(&(*root)->dir, (*root)->dados.nome);
            if(fatorBalanceamentoNode(*root) >= 2){
                if(alturaNode((*root)->esq->dir) <= alturaNode((*root)->esq->esq))
                    rotacaoLL(root);
                else
                    rotacaoLR(root);
            }
        }
        return 1;
    }
    return res;
}

// Buscas

void buscaEmOrdemAVL(AVLMunicipio* root){
    if(root == NULL || *root == NULL) return;
    buscaEmOrdemAVL(&(*root)->dir);
    printf("%s   ", (*root)->dados.nome);
    buscaEmOrdemAVL(&(*root)->esq);
}
