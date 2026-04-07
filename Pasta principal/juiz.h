#ifndef JUIZ_H
#define JUIZ_H

#include <stdio.h>

//Criei uma struct chamada Juiz para armazenar os dados de cada julgamento
typedef struct {
    //Dividi entre os tipos de char e os tipos de inteiros
    char sigla_tribunal[10];
    char municipio_oj[50];
    char nome[100];

    //Meta1
    int julgados_2026;
    int casos_novos;
    int dessobrestados_2026;
    int suspensos_2026;
    //Meta2A
    int julgm2_a;
    int distm2_a;
    int suspm2_a;
    //Meta2Ant
    int julgm2_ant;
    int distm2_ant;
    int suspm2_ant;
    int desom2_ant;
    //Meta4A
    int julgm4_a;
    int distm4_a;
    int suspm4_a;
    //Meta4B
    int julgm4_b;
    int distm4_b;
    int suspm4_b;


    float meta2;

} Juiz;

//Criei outra struct com a Lista de Juizes (precisei fazer isso para não me perder)
typedef struct {

    Juiz *dados;
    int capacidade;
    int quantidade;
}Lista;

//Criei uma struct para gerar o resumo
typedef struct {
    char sigla[15];
    int s_julgados, s_casos, s_susp, s_dessob;              // Meta 1
    int s_julgm2a, s_distm2a, s_suspm2a;                    // Meta 2A
    int s_julgm2ant, s_distm2ant, s_suspm2ant, s_desom2ant; // Meta 2Ant
    int s_julgm4a, s_distm4a, s_suspm4a;                    // Meta 4A
    int s_julgm4b, s_distm4b, s_suspm4b;                    // Meta 4B

    // Resultados das Metas
    float m1, m2a, m2ant, m4a, m4b;
} ResumoTribunal;

#define ERRO -999

//Coloquei todas as declarações aqui
void lerTabela (char * Arquivo, Lista * li);
Lista* callList(int capacidade_inicial);
void concatenarArquivos(const char *dado_Entrada, FILE *dado_Saida, int prim_cabeçalho);
void filtrarMunicipio(Lista *li, char *municipio);

#endif


