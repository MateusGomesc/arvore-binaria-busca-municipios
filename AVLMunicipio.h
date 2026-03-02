#ifndef AVLMUNICIPIO_H
#define AVLMUNICIPIO_H
#include "Models.h"
typedef struct node* AVLMunicipio;

AVLMunicipio* criaAVLMunicipio();
void liberaAVLMunicipio(AVLMunicipio* root);
int insereAVLMunicipio(AVLMunicipio* root, struct Municipio municipio);
int removeAVLMunicipio(AVLMunicipio* root, char* nome);
int carregarMunicipiosAVL(char* arquivo, AVLMunicipio* root);
void buscaEmOrdemAVL(AVLMunicipio* root);
#endif
