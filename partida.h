#ifndef PARTIDA_H
#define PARTIDA_H
#include "datatypes.h"

void carregarPartidas(void);
void salvarPartidas(void);

void registrarPartida(int id_jogador, int modo, int venceu, int pontuacao);
void listarPartidas(void);
void buscarPartidasPorJogador(void);
void excluirPartida(void);
void removerPartidasDoJogador(int id_jogador);
void mostrarRanking(void);

#endif