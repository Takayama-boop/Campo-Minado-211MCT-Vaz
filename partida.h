#ifndef PARTIDA_H
#define PARTIDA_H
#include "datatypes.h"

void carregarPartidas(void);
void salvarPartidas(void);
/* Cria o registro da partida (id automatico) e salva em arquivo. */
void registrarPartida(int id_jogador, int modo, int venceu, int pontuacao);
void listarPartidas(void);
void buscarPartidasPorJogador(void);
void excluirPartida(void);
/* Usada ao excluir um jogador: remove todas as partidas dele. */
void removerPartidasDoJogador(int id_jogador);
/* Regra de negocio: ranking por pontuacao total. */
void mostrarRanking(void);

#endif
