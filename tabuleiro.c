#include <stdio.h>
#include <stdlib.h>
#include "tabuleiro.h"

//DEtermina o tam do tabuleiro que o jogador escolheu e declara o total de minas que deve haver

int iniciarTabuleiro(Tabuleiro *t, int modo) {
    switch (modo) {
        case 1: t->tam = 5;  t->total_minas = 5;  break;
        case 2: t->tam = 8;  t->total_minas = 10; break;
        case 3: t->tam = 10; t->total_minas = 15; break;
        default: return 0;
    }
    t->reveladas = 0;
    for (int l = 0; l < MAX; l++)
        for (int c = 0; c < MAX; c++) {
            t->minas[l][c] = 0;
            t->revelada[l][c] = 0;
        }

    // bombas++ so acontece quando a casa estava livre
    for (int colocadas = 0; colocadas < t->total_minas; ) {
        int l = rand() % t->tam, c = rand() % t->tam;
        if (!t->minas[l][c]) {
            t->minas[l][c] = 1;
            colocadas++;
        }
    }
    return 1;
}
//A função vizinha mostra quantas bombas tem do lado na interface do tabuleiro.

int contarVizinhas(const Tabuleiro *t, int linha, int coluna) {
    int total = 0;
    for (int l = linha - 1; l <= linha + 1; l++)
        for (int c = coluna - 1; c <= coluna + 1; c++)
            if (l >= 0 && l < t->tam && c >= 0 && c < t->tam)
                total += t->minas[l][c];
    return total;
}
//Basicamente, so revela a casa que o jogador escolheu se ela não foi jogada ainda e tiver dentro dos limites do tabuleiro

int revelar(Tabuleiro *t, int linha, int coluna) {
    if (linha < 0 || linha >= t->tam || coluna < 0 || coluna >= t->tam)
        return 0;
    if (t->revelada[linha][coluna])
        return 0;

    t->revelada[linha][coluna] = 1;
    t->reveladas++;
    int novas = 1;

    if (contarVizinhas(t, linha, coluna) == 0)
        for (int l = linha - 1; l <= linha + 1; l++)
            for (int c = coluna - 1; c <= coluna + 1; c++)
                novas += revelar(t, l, c);
    return novas;
}

//Cria o tabuleiro e mostra as outras funções (quantas bombas tem do lado, se ja foi revelada etc)

void exibirTabuleiro(const Tabuleiro *t, int mostrarMinas) {
    printf("\n    ");
    for (int c = 0; c < t->tam; c++)
        printf("%2d ", c);
    printf("\n");

    for (int l = 0; l < t->tam; l++) {
        printf("%2d  ", l);
        for (int c = 0; c < t->tam; c++) {
            if (mostrarMinas && t->minas[l][c])
                printf(" 💣 ");
            else if (t->revelada[l][c])
                printf("%2d ", contarVizinhas(t, l, c));
            else
                printf(" . ");
        }
        printf("\n");
    }
    printf("\n");
}
