#ifndef BSTMUNICIPIO_H
#define BSTMUNICIPIO_H
#include "Models.h"
typedef struct node* BSTMunicipio;

BSTMunicipio* criaBSTMunicipio();
void liberaBSTMunicipio(BSTMunicipio* root);
int carregarMunicipios(char* arquivo, BSTMunicipio* root);
int insereBSTMunicipio(BSTMunicipio* root, struct Municipio municipio);
void buscaEmOrdem(BSTMunicipio* root);
float mediaPopulacional(BSTMunicipio* root);
int removeBSTMunicipio(BSTMunicipio* root, char* nome);
struct Municipio buscaEmOrdemPorNome(BSTMunicipio* root, char* nome);
int carregarMunicipiosBST(char* arquivo, BSTMunicipio* root);
void mostrarPopulacaoMaiorQue(BSTMunicipio* root, int x);
void mostrarDensidade(BSTMunicipio* root);
float percentualRelacaoBrasil(BSTMunicipio* root);
void listarMunicipios(BSTMunicipio* root);
struct Municipio cidadeMaiorPopulacao(BSTMunicipio* root);
int contarMunicipios(BSTMunicipio* root);
#endif
