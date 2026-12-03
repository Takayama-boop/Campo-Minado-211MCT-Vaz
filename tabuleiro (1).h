#ifndef TABULEIRO_H
#define TABULEIRO_H
#include "datatypes.h"

int iniciarTabuleiro(Tabuleiro *t, int modo);
int contarVizinhas(const Tabuleiro *t, int linha, int coluna);
int revelar(Tabuleiro *t, int linha, int coluna);
void exibirTabuleiro(const Tabuleiro *t, int mostrarMinas);

#endif