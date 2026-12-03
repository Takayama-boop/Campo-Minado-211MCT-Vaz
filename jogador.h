#ifndef JOGADOR_H
#define JOGADOR_H
#include "datatypes.h"

void carregarJogadores(void);
void salvarJogadores(void);
void cadastrarJogador(void);
void listarJogadores(void);
void buscarJogador(void);
void alterarJogador(void);
void excluirJogador(void);


int indiceJogador(int id);
int totalJogadores(void);
int idDoJogador(int indice);
const char *nomeDoJogador(int indice);

#endif