#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BSTMunicipio.h"

struct node{
    struct Municipio dados;
    struct node* esq;
    struct node* dir;
};

// Criacao
BSTMunicipio* criaBSTMunicipio(){
    BSTMunicipio* root = (BSTMunicipio*) malloc(sizeof(BSTMunicipio));
    if(root != NULL)
        *root = NULL;
    return root;
}

// Liberacao da memoria
void liberaNode(struct node* node){
    if(node == NULL) return;
    liberaNode(node->esq);
    liberaNode(node->dir);
    free(node);
    node = NULL;
}

void liberaBSTMunicipio(BSTMunicipio* root){
    if(root == NULL) return;
    liberaNode(*root);
    free(root);
}

// Insercao
int carregarMunicipiosBST(char* arquivo, BSTMunicipio* root){
    FILE* file = fopen(arquivo, "r");
    int cont = 0;

    if(file == NULL){
        printf("Erro ao carregar o arquivo de municipios na árvore binária!\n");
        exit(1);
    }

    char linha[200];
    fgets(linha, sizeof(linha), file); // Pulando linha de cabecalho
    while(fgets(linha, sizeof(linha), file)){
        struct Municipio m;

        strcpy(m.nome, strtok(linha, ";"));
        m.area = atof(strtok(NULL, ";"));
        m.populacao = atoi(strtok(NULL, ";"));

        if(insereBSTMunicipio(root, m))
            cont++;
    }

    fclose(file);
    return cont;
}

int insereBSTMunicipio(BSTMunicipio* root, struct Municipio municipio){
    if(root == NULL) return 0;

    // Criando novo no na memoria
    struct node* novo = (struct node*) malloc(sizeof(struct node));
    if(novo == NULL) return 0;
    novo->dados = municipio;
    novo->dir = NULL;
    novo->esq = NULL;

    // Caso arvore vazia
    if(*root == NULL){
        *root = novo;
    }
    else{
        struct node* atual = *root;
        struct node* anterior = NULL;

        // Percorrendo arvore procurando no folha correto
        while(atual != NULL){
            anterior = atual;

            // Caso elemento ja exista
            if(strcmp(atual->dados.nome, municipio.nome) == 0){
                free(novo);
                return 0;
            }

            if(strcmp(atual->dados.nome, municipio.nome) > 0)
                atual = atual->dir;
            else
                atual = atual->esq;
        }

        // Descobrindo se temos que colocar na direita ou esquerda do no encontrado
        if(strcmp(anterior->dados.nome, municipio.nome) > 0)
            anterior->dir = novo;
        else
            anterior->esq = novo;
    }
    return 1;
}

// Remocao
struct node* removeAtual(struct node* atual){
    struct node *node1, *node2;

    // Caso no folha ou no com 1 filho
    if(atual->esq == NULL){
        node2 = atual->dir;
        free(atual);
        return node2;
    }

    // Procurando filho mais a direita na subarvore da esquerda
    node1 = atual;
    node2 = atual->esq;
    while(node2->dir != NULL){
        node1 = node2;
        node2 = node2->dir;
    }

    // Copia o no encontrado para o no removido
    if(node1 != atual){
        node1->dir = node2->esq;
        node2->esq = atual->esq;
    }
    node2->dir = atual->dir;
    free(atual);
    return node2;
}

int removeBSTMunicipio(BSTMunicipio* root, char* nome){
    if(root == NULL) return 0;

    struct node* anterior = NULL;
    struct node* atual = *root;

    // Percorrendo arvore ate encontrar o valor
    while(atual != NULL){
        if(strcmp(atual->dados.nome, nome) == 0){
            if(atual == *root) // Caso seja a raiz
                *root = removeAtual(atual);
            else{
                if(anterior->dir == atual)
                    anterior->dir = removeAtual(atual);
                else
                    anterior->esq = removeAtual(atual);
            }
            return 1;
        }
        anterior = atual;
        if(strcmp(atual->dados.nome, nome) > 0)
            atual = atual->dir;
        else
            atual = atual->esq;
    }
    return 0;
}

// Buscas

// Busca Em Ordem (alfabetica)
void buscaEmOrdem(BSTMunicipio* root){
    if(root == NULL) return;
    if(*root == NULL) return;
    buscaEmOrdem(&(*root)->dir);
    printf("%s  ", (*root)->dados.nome);
    buscaEmOrdem(&(*root)->esq);
}

// Media populacional
void buscaEmOrdemMediaPopulacional(struct node* node, int* contador, float* soma){
    if(node == NULL) return;
    buscaEmOrdemMediaPopulacional(node->dir, contador, soma);
    *soma += node->dados.populacao;
    (*contador)++;
    buscaEmOrdemMediaPopulacional(node->esq, contador, soma);
}

float mediaPopulacional(BSTMunicipio* root){
    float soma = 0;
    int contador = 0;
    buscaEmOrdemMediaPopulacional(*root, &contador, &soma);
    return (soma / contador);
}

// Busca por nome
struct Municipio buscaEmOrdemPorNome(BSTMunicipio* root, char* nome){
    if(root == NULL || *root == NULL){
        struct Municipio m;
        strcpy(m.nome, "");
        m.area = 0;
        m.populacao = 0;
        return m;
    }

    if(strcmp((*root)->dados.nome, nome) == 0)
        return (*root)->dados;
    if(strcmp((*root)->dados.nome, nome) > 0)
        return buscaEmOrdemPorNome(&(*root)->dir, nome);
    else
        return buscaEmOrdemPorNome(&(*root)->esq, nome);
}

// Funcionalidades especificas

// Contar numero de municipios
int contarMunicipios(BSTMunicipio* root){
    if(root == NULL || *root == NULL) return 0;
    return contarMunicipios(&(*root)->dir) + contarMunicipios(&(*root)->esq) + 1;
}

// Mostrar municipios com mais de certos habitantes
void mostrarPopulacaoMaiorQue(BSTMunicipio* root, int x){
    if(root == NULL || *root == NULL) return;
    mostrarPopulacaoMaiorQue(&(*root)->dir, x);
    if((*root)->dados.populacao > x)
        printf("%s   ", (*root)->dados.nome);
    mostrarPopulacaoMaiorQue(&(*root)->esq, x);
}

// Listar densidades
void mostrarDensidade(BSTMunicipio* root){
    if(root == NULL || *root == NULL) return;
    mostrarDensidade(&(*root)->dir);
    printf("%s = %.2f hab/km²\n", (*root)->dados.nome, (*root)->dados.populacao / (*root)->dados.area);
    mostrarDensidade(&(*root)->esq);
}

// Percentual da arvore em relacao ao Brasil em area
float somatorioAreasArvore(BSTMunicipio* root){
    if(root == NULL || *root == NULL) return 0;
    return somatorioAreasArvore(&(*root)->dir) + somatorioAreasArvore(&(*root)->esq) + (*root)->dados.area;
}

float percentualRelacaoBrasil(BSTMunicipio* root){
    float somaArvore = somatorioAreasArvore(root);
    return ((somaArvore / 8510000) * 100);
}

// Listagem das cidades e suas informacoes em ordem alfabetica (em ordem)
void listarMunicipios(BSTMunicipio* root){
    if(root == NULL || *root == NULL) return;
    listarMunicipios(&(*root)->dir);
    printf("Nome: %s\n", (*root)->dados.nome);
    printf("Área: %.2f km²\n", (*root)->dados.area);
    printf("População: %d\n", (*root)->dados.populacao);
    printf("Densidade: %.2f hab/km²\n\n", (*root)->dados.populacao / (*root)->dados.area);
    listarMunicipios(&(*root)->esq);
}

// Procura cidade com maior populacao
struct Municipio cidadeMaiorPopulacao(BSTMunicipio* root){
    if(root == NULL || *root == NULL){
        struct Municipio m;
        m.populacao = -1;
        return m;
    }

    struct Municipio m1 = cidadeMaiorPopulacao(&(*root)->dir);
    struct Municipio m2 = cidadeMaiorPopulacao(&(*root)->esq);

    if((*root)->dados.populacao > m1.populacao && (*root)->dados.populacao > m2.populacao)
        return (*root)->dados;
    else if(m1.populacao > (*root)->dados.populacao && m1.populacao > m2.populacao)
        return m1;
    else
        return m2;
}
