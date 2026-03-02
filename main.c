#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include "BSTMunicipio.h"
#include "AVLMunicipio.h"

int main()
{
    setlocale(LC_ALL, "Portuguese");

    printf("========== Árvore Binária de Busca - Municípios ==========\n\n");

    BSTMunicipio* arvBin = criaBSTMunicipio();

    printf("Carregando municípios a partir de municipios.csv...\n");
    int res = carregarMunicipiosBST("municipios.csv", arvBin);
    printf("%d municípios carregados para a árvore.\n\n", res);

    printf("Lista de municípios: ");
    buscaEmOrdem(arvBin);
    printf("\n\n");

    printf("Quantidade de municipios: %d\n\n", contarMunicipios(arvBin));

    printf("Municípios com mais de 100.000 habitantes: ");
    mostrarPopulacaoMaiorQue(arvBin, 100000);
    printf("\n\n");

    printf("Listagem das densidades:\n");
    mostrarDensidade(arvBin);
    printf("\n\n");

    printf("Arvore ocupa %.2f por cento do Brasil.\n\n", percentualRelacaoBrasil(arvBin));

    printf("Lista de municípios com informações:\n");
    listarMunicipios(arvBin);
    printf("\n");

    struct Municipio m = cidadeMaiorPopulacao(arvBin);
    printf("Cidade com maior população: %s\n\n", m.nome);

    printf("Buscando por Araguari...\n");
    m = buscaEmOrdemPorNome(arvBin, "Araguari");
    if(strcmp(m.nome, "") != 0){
        printf("Nome: %s\n", m.nome);
        printf("Área: %.2f km²\n", m.area);
        printf("População: %d\n", m.populacao);
    }
    else{
        printf("Município não encontrado!\n");
    }

    printf("Removendo Araguari...\n\n");
    removeBSTMunicipio(arvBin, "Araguari");

    printf("Média populacional: %.2f\n\n", mediaPopulacional(arvBin));

    liberaBSTMunicipio(arvBin);

    printf("Convertendo para árvore AVL...\n\n");

    AVLMunicipio* arvAVL = criaAVLMunicipio();
    res = carregarMunicipiosAVL("municipios.csv", arvAVL);
    printf("%d municípos carregados para a árvore AVL.\n\n", res);

    printf("Busca em ordem na árvore AVL: ");
    buscaEmOrdemAVL(arvAVL);
    printf("\n\n");

    printf("Removendo Uberaba...\n\n");
    removeAVLMunicipio(arvAVL, "Uberaba");

    printf("Busca em ordem na árvore AVL depois da remoção: ");
    buscaEmOrdemAVL(arvAVL);
    printf("\n");

    liberaAVLMunicipio(arvAVL);

    return 0;
}
