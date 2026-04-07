#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "juiz.h"

// Criei uma função para concatenar questão 1
void concatenarArquivos(const char *dado_Entrada, FILE *dado_Saida, int prim_cabeçalho) {
    
    FILE *original = fopen(dado_Entrada, "r");
    
    if (original == NULL) {
        printf("ERRO: Nao foi possivel abrir %s\n", dado_Entrada);
        return;
    }

    //reservo o tamanho da linha
    char linha[2048];
    
    // Se não for o primeiro cabeçalho eu pulo ele
    if (!prim_cabeçalho) {
        fgets(linha, sizeof(linha), original);
    }

    // E então copio tudo o que restou para o dado_saida
    while (fgets(linha, sizeof(linha), original)) {
        fputs(linha, dado_Saida);
    }

    fclose(original);
}

//Criei uma função que chama a lista de juizes
Lista * callList(int capacidade_inicial){

    //defino que o ponteiro li terá o tamanho da lista
    Lista * li = ((Lista *) malloc(sizeof(Lista)));

    if (li != NULL) {

        //defino que dentro da li a capacidade e a quantidade terão esses valores
        li->capacidade = capacidade_inicial;
        li->quantidade = 0;

        //defino que dentro da li os dados terão a alocação do tamanho das info do Juiz
        li->dados = ((Juiz *) malloc(capacidade_inicial* sizeof(Juiz)));

        if(li->dados == NULL){
            //libero o espaço caso não tenha nada
            free(li);
            return NULL;
        }
    }return li;
}

//Função principal do projeto
void lerTabela (char * Arquivo, Lista *li) {

    FILE * doc_original = fopen(Arquivo,"r");

    if(doc_original == NULL) {
        printf("ERRO: o arquivo '%s' não pode ser aberto!\n", Arquivo);
        exit(1);
    }

    // Buffer para ler cada linha e Pula a primeira linha do cabeçalho
    char Buffer[2048]; 
    fgets(Buffer, sizeof(Buffer), doc_original); 

    // Crio um loop para ler o arquivo linha por linha com fgets
    while(fgets(Buffer, sizeof(Buffer), doc_original)) {
        
        // Ele ignora as linhas em branco que tenham no meio do arquivo para tirar o erro com o Cruzeiro do Sul
        if(Buffer[0] == '\n' || Buffer[0] == '\r') {
            continue;
        }

        // Uso o memset para zerar a memória da struct por que estava tendo problemas com o lixo das leituras anteriores
        memset(&li->dados[li->quantidade], 0, sizeof(Juiz));

        // Tenta extrair os dados da linha que está no Buffer usando sscanf
        int campos_lidos = sscanf(Buffer,
            // uso o * nos campos para poder ignorar o que não é pra ser lido e o que é para ser lido
            // 1. sigla_tribunal
            "\"%[^\"]\","
            // 2. procedimento (ignorado)
            "\"%*[^\"]\","
            // 3. ramo_justica (ignorado)
            "\"%*[^\"]\","
            // 4. sigla_grau (ignorado)
            "\"%*[^\"]\","
            // 5. uf_oj (ignorado)
            "\"%*[^\"]\","
            // 6. municipio_oj
            "\"%[^\"]\","
            // 7. id_ultimo_oj (ignorado)
            "%*d,"
            // 8. nome
            "\"%[^\"]\","
            // 9. mesano_cnm1 (ignorado)
            "\"%*[^\"]\","
            // 10. mesano_sent (ignorado)
            "\"%*[^\"]\","

            // int para os numeros
            "%d,%d,%*d,%d,%d,%*d,%d,%d,%d,%*d,%d,%d,%d,%d,%*d,%d,%d,%d,%*d,%d,%d,%d",
            
            // E coloco as variáveis que vão receber os dados
            li->dados[li->quantidade].sigla_tribunal,       // 1
            li->dados[li->quantidade].municipio_oj,         // 6
            li->dados[li->quantidade].nome,                 // 8
            &li->dados[li->quantidade].casos_novos,         // 11
            &li->dados[li->quantidade].julgados_2026,       // 12
            &li->dados[li->quantidade].suspensos_2026,      // 14
            &li->dados[li->quantidade].dessobrestados_2026, // 15
            &li->dados[li->quantidade].distm2_a,            // 17
            &li->dados[li->quantidade].julgm2_a,            // 18
            &li->dados[li->quantidade].suspm2_a,            // 19
            &li->dados[li->quantidade].distm2_ant,          // 21
            &li->dados[li->quantidade].julgm2_ant,          // 22
            &li->dados[li->quantidade].suspm2_ant,          // 23
            &li->dados[li->quantidade].desom2_ant,          // 24
            &li->dados[li->quantidade].distm4_a,            // 26
            &li->dados[li->quantidade].julgm4_a,            // 27
            &li->dados[li->quantidade].suspm4_a,            // 28
            &li->dados[li->quantidade].distm4_b,            // 30
            &li->dados[li->quantidade].julgm4_b,            // 31
            &li->dados[li->quantidade].suspm4_b             // 32
        );

        // Se os campos de texto principais foram lidos, ele soma no campo de quantidade da lista
        if (campos_lidos >= 3) {
            li->quantidade++;

            // Verificação para caso precisar aumentar a capacidade da lista com o realloc
            if (li->quantidade == li->capacidade){

                //primeiro dobro a capacidade da lista
                int nova_capacidade = li->capacidade * 2;

                // E usei um auxiliar para poder fazer a troca dos valores
                Juiz *aux = ((Juiz*) realloc(li->dados, nova_capacidade * sizeof(Juiz)));

                if(aux == NULL){
                    printf("Erro: Não foi possivel expandir a memória da lista!\n");
                    break; 
                } else {
                    // E aqui faço a troca
                    li->dados = aux;
                    li->capacidade = nova_capacidade;
                }
            }
        }
    }

    fclose(doc_original);
    printf("Arquivo %s lido com sucesso!\n Quantidade lida ate o momento: %d\n", Arquivo, li->quantidade);
}

// Criei uma função para poder dividir os valores da somatórias e fazer a divisão por zero
float calcularMeta(int numerador, int denominador) {
    if (denominador == 0) {
        return 0.0;
    } else {

        // Se tiver algo ele vai tranformar um dos números em float para o resultado ter vírgula como ensinou em aula
        float resultado = (float)numerador / denominador;
        
        return resultado;
    }
}

// Crio a Função para poder criar o resumo
void gerarResumo(Lista *li) {

    // Criei um array com as siglas do tribunal para as medidas do resumo
    const char *siglas[] = {
        "TRE-AC", "TRE-AL", "TRE-AM", "TRE-AP", "TRE-BA", "TRE-CE", "TRE-DF", "TRE-ES", "TRE-GO", 
        "TRE-MA", "TRE-MG", "TRE-MS", "TRE-MT", "TRE-PA", "TRE-PB", "TRE-PE", "TRE-PI", "TRE-PR", 
        "TRE-RJ", "TRE-RN", "TRE-RO", "TRE-RR", "TRE-RS", "TRE-SC", "TRE-SE", "TRE-SP", "TRE-TO"
    };

    // Zero ele para não dar erro quando criar novamente
    ResumoTribunal res[27] = {0};
    
    // Coloco um for para pegar os valores
    for (int i = 0; i < li->quantidade; i++) {
            for (int j = 0; j < 27; j++){
            if (strcmp(li->dados[i].sigla_tribunal, siglas[j]) == 0){ 
            strcpy(res[j].sigla, siglas[j]);
            
            //Meta1
            res[j].s_julgados += li->dados[i].julgados_2026;
            res[j].s_casos += li->dados[i].casos_novos;
            res[j].s_dessob += li->dados[i].dessobrestados_2026;
            res[j].s_susp += li->dados[i].suspensos_2026;

            //Meta 2A
            res[j].s_julgm2a += li->dados[i].julgm2_a;
            res[j].s_distm2a += li->dados[i].distm2_a;
            res[j].s_suspm2a += li->dados[i].suspm2_a;
            
            //Meta 2Ant
            res[j].s_julgm2ant += li->dados[i].julgm2_ant;
            res[j].s_distm2ant += li->dados[i].distm2_ant;
            res[j].s_suspm2ant += li->dados[i].suspm2_ant;
            res[j].s_desom2ant += li->dados[i].desom2_ant;

            // Meta 4A 
            res[j].s_julgm4a  += li->dados[i].julgm4_a;
            res[j].s_distm4a  += li->dados[i].distm4_a;
            res[j].s_suspm4a  += li->dados[i].suspm4_a;
            
            // Meta 4B
            res[j].s_julgm4b  += li->dados[i].julgm4_b;
            res[j].s_distm4b  += li->dados[i].distm4_b;
            res[j].s_suspm4b  += li->dados[i].suspm4_b;
            break;
            }
        }
    }

    // Crio o arquivo para exportar o resumo
    FILE *f_resumo = fopen("resumo.csv", "w");

    if (f_resumo == NULL){
        return;
    }

    // Printo o Cabeçalho
    fprintf(f_resumo, "sigla_tribunal,total_julgados,Meta1,Meta2A,Meta2Ant,Meta4A,Meta4B\n");

    // Faço um For para poder calcular os somatório
    for (int j = 0; j < 27; j++) {

        //Meta 1 = Σ Julgados / (Σ Casos + Σ Dessobrestados - Σ Suspensos)
        int baixo1 = res[j].s_casos + res[j].s_dessob - res[j].s_susp;
        int cima1  = res[j].s_julgados;
        res[j].m1  = calcularMeta(cima1, baixo1);


        // Meta 2A = Σ JulgM2_A / (Σ DistM2_A - Σ SuspM2_A)
        int baixo2a = res[j].s_distm2a - res[j].s_suspm2a;
        int cima2a  = res[j].s_julgm2a;
        res[j].m2a  = calcularMeta(cima2a, baixo2a);

        // Meta 2Ant = Σ JulgM2_Ant / (Σ DistM2_Ant + Σ DesoM2_Ant - Σ SuspM2_Ant)
        int baixo2ant = res[j].s_distm2ant + res[j].s_desom2ant - res[j].s_suspm2ant;
        int cima2ant  = res[j].s_julgm2ant;
        res[j].m2ant  = calcularMeta(cima2ant, baixo2ant);

        // Meta 4A = Σ JulgM4_A / (Σ DistM4_A - Σ SuspM4_A)
        int baixo4A = res[j].s_distm4a - res[j].s_suspm4a;
        int cima4A = res[j].s_julgm4a;
        res[j].m4a  = calcularMeta(cima4A, baixo4A);

        // Meta 4B = Σ JulgM4_B / (Σ DistM4_B - Σ SuspM4_B)
        int baixo4B = res[j].s_distm4b - res[j].s_suspm4b;
        int cima4B  = res[j].s_julgm4b;
        res[j].m4b = calcularMeta(cima4B, baixo4B);

        // Escreve no CSV
        fprintf(f_resumo, "%s,%d,%.4f,%.4f,%.4f,%.4f,%.4f\n", 
                res[j].sigla, res[j].s_julgados, 
                res[j].m1, res[j].m2a, res[j].m2ant, res[j].m4a, res[j].m4b);
    }
    fclose(f_resumo);
    printf("Seu resumo.csv foi gerado e ja esta pronto!\n");
}

//Crio a função para filtrar o municipio
void filtrarMunicipio(Lista *li, char *municipio) {

    //Defino o tamanho e saida
    char nomeSaida[110];
    sprintf(nomeSaida, "%s.csv", municipio);
    
    FILE *f_mun = fopen(nomeSaida, "w");

    if(f_mun == NULL){
         return;
    }

    fprintf(f_mun, "sigla_tribunal,municipio_oj,nome,julgados_2026\n");

    int encontrados = 0;

    //DEBUG
    printf("\n--- Comparando Municipios ---\n");
    printf("Buscando por: '%s'\n", municipio);
    
    // For para um comparativo se o municipio corresponde com o filtrado
    for (int i = 0; i < li->quantidade; i++) {

        printf("Comparando com: '%s'\n", li->dados[i].municipio_oj);

        if (_stricmp(li->dados[i].municipio_oj, municipio) == 0) {
            fprintf(f_mun, "%s,%s,%s,%d\n", 
                    li->dados[i].sigla_tribunal, 
                    li->dados[i].municipio_oj, 
                    li->dados[i].nome,
                    li->dados[i].julgados_2026);
            encontrados++;
        }
    }
    
    printf("--- FIM DEBUG ---\n\n");

    fclose(f_mun);
    printf("A Pesquisa foi concluida! %d registros foram encontrados para %s.\n", encontrados, municipio);
}