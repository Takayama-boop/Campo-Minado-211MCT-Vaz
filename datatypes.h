#ifndef DATATYPES_H
#define DATATYPES_H

#define MAX 10            /* maior tabuleiro (10x10) */
#define MAXJOGADORES 100
#define MAXPARTIDAS 500
#define NOME 50


typedef struct {
    int id;
    char nome[NOME];
} Jogador;

typedef struct {
    int id_partida;
    int id_jogador;   
    int modo;         
    int venceu;       
    int pontuacao;
} Partida;


typedef struct {
    int tam;
    int total_minas;
    int reveladas;
    int minas[MAX][MAX];
    int revelada[MAX][MAX];
} Tabuleiro;

#endif
