#ifndef TABULEIRO_H
#define TABULEIRO_H
#include "datatypes.h"

/* Configura o tabuleiro conforme o modo (1, 2 ou 3) e sorteia as minas.
   Retorna 1 se o modo e valido, 0 caso contrario. */
int iniciarTabuleiro(Tabuleiro *t, int modo);
/* Quantidade de minas nas 8 casas vizinhas. */
int contarVizinhas(const Tabuleiro *t, int linha, int coluna);
/* Revela a casa (e, se for 0, as vizinhas em cascata).
   Retorna quantas casas foram reveladas. Nao trata mina: quem chama verifica antes. */
int revelar(Tabuleiro *t, int linha, int coluna);
/* Desenha o tabuleiro. Se mostrarMinas != 0, exibe as minas (fim de jogo). */
void exibirTabuleiro(const Tabuleiro *t, int mostrarMinas);

#endif
