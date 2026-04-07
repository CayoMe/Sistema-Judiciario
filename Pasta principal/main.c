#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "juiz.h"

int main() {

    //Primeiro irei gerar o arquivo para concatenar
    FILE * doc_gerado = fopen("conca.csv", "w");
    if(doc_gerado==NULL){
        printf("ERRO: Nao foi possivel criar o arquivo conca.csv\n");
        return 1;
    }

    //Criei um array com os arquivos da Base de dados com a sigla do tribunal
    const char* arquivos_csv[] = {
        "teste_TRE-AC.csv", "teste_TRE-AL.csv", "teste_TRE-AM.csv", "teste_TRE-AP.csv",
        "teste_TRE-BA.csv", "teste_TRE-CE.csv", "teste_TRE-DF.csv", "teste_TRE-ES.csv",
        "teste_TRE-GO.csv", "teste_TRE-MA.csv", "teste_TRE-MG.csv", "teste_TRE-MS.csv",
        "teste_TRE-MT.csv", "teste_TRE-PA.csv", "teste_TRE-PB.csv", "teste_TRE-PE.csv",
        "teste_TRE-PI.csv", "teste_TRE-PR.csv", "teste_TRE-RJ.csv", "teste_TRE-RN.csv",
        "teste_TRE-RO.csv", "teste_TRE-RR.csv", "teste_TRE-RS.csv", "teste_TRE-SC.csv",
        "teste_TRE-SE.csv", "teste_TRE-SP.csv", "teste_TRE-TO.csv"
    };

    //Reservei o espaço para elas
    int num_arquivos = sizeof(arquivos_csv)/ sizeof(arquivos_csv[0]);
    char caminho_completo[256];

    //Criei um for para os arquivos serem lidos e gravados no arquivo conca.csv
    printf("Gerando conca.csv...\n");
    for (int i = 0; i < num_arquivos; i++) {
        strcpy(caminho_completo, "Base de Dados\\");
        strcat(caminho_completo, arquivos_csv[i]);
        
        // No primeiro arquivo eu quero colocar apenas primeiro cabeçalho então indico que i == 0 
        concatenarArquivos(caminho_completo, doc_gerado, (i == 0));
    }

    //fecho o arquivo gerado
    fclose(doc_gerado); 
    printf("Concatenacao concluida!\n");

    // Carrego minha lista para a memória, só pra poder usar nos calculos de somatórias da questão 2
    Lista *minhaLista = callList(100);

    if(minhaLista == NULL) {
        printf("ERRO: não foi possivel alocar a lista!\n");
        exit(1);
    }

    //Debug
    printf("Carregando dados para a memoria...\n");

    // Agora chamo minha função lerTabela com o arquivo concatenado
    lerTabela("conca.csv", minhaLista);



    // Debugs

    printf("\n--- Log dos Processos Feitos ---\n");
    printf("\nTotal de Linhas lidas na lista: %d\n", minhaLista->quantidade);
    printf("\nCapacidade total que a lista possui atualmente: %d\n", minhaLista->capacidade);

    // Só para mostrar se os 3 primeiros tão funcionando e tudo tá OK
    // for(int i = 0; i < 3 && i < minhaLista->quantidade; i++) {
    // printf("Juiz[%d]: %s | Tribunal: %s | Julgados: %d\n", 
    //         i, 
    //         minhaLista->dados[i].nome, 
    //         minhaLista->dados[i].sigla_tribunal,
    //         minhaLista->dados[i].julgados_2026);
    // }

    // // Testando para ver se a ultima entrada aparece para ver se o realloc e o final do arquivo funcionaram
    // if(minhaLista->quantidade > 0) {
    // int u = minhaLista->quantidade - 1;
    // printf("\nJuiz[%d] (ÚLTIMO): %s | Tribunal: %s | Julgados: %d\n", 
    //         u, 
    //         minhaLista->dados[u].nome, 
    //         minhaLista->dados[u].sigla_tribunal,
    //         minhaLista->dados[u].julgados_2026);
    // }

    //Filtro do Municipio
    char busca[100];
    printf("\nDigite o nome do municipio que você deseja filtrar: ");
    scanf(" %[^\n]", busca); 

    // Chama a função de filtro
    filtrarMunicipio(minhaLista, busca);
    
    return 0;
}