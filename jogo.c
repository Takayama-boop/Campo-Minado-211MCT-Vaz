#include <stdio.h>
#include "jogo.h"
#include "tabuleiro.h"
#include "player.h"
#include "partida.h"
#include "utils.h"

//Aplica as funcionalidades das regras (Tem que ter ID,regra da pontuação, perdeu ou não etc)
void jogar(void) {
    int id = lerInt("Digite seu ID para dar entrada na partida: ");
    if (indiceJogador(id) < 0) {
        printf("ID nao cadastrado. Cadastre-se primeiro.\n");
        return;
    }

    int modo = lerInt("Escolha o modo:\n1 - 5x5\n2 - 8x8\n3 - 10x10\n> ");
    Tabuleiro t;
    if (!iniciarTabuleiro(&t, modo)) {
        printf("Modo de jogo invalido!\n");
        return;
    }

    int pontos = 0, perdeu = 0;
    int seguras = t.tam * t.tam - t.total_minas;

    while (!perdeu && t.reveladas < seguras) {
        exibirTabuleiro(&t, 0);
        int linha = lerInt("Escolha uma linha (-1 para desistir): ");
        if (linha == -1) {
            printf("Partida cancelada.\n");
            return;
        }
        int coluna = lerInt("Escolha uma coluna: ");

        if (linha < 0 || linha >= t.tam || coluna < 0 || coluna >= t.tam ||
            t.revelada[linha][coluna]) {
            printf("Jogada invalida\n");
            continue;
        }
        if (t.minas[linha][coluna])
            perdeu = 1;
        else
            pontos += revelar(&t, linha, coluna) * 10 * modo;
    }

    exibirTabuleiro(&t, 1);
    if (perdeu) {
        printf("KABOOOOOOOOOM!!!!!!\nVoce perdeu!\n");
    } else {
        pontos += 100 * modo;
        printf("Voce venceu, parabens!\n");
    }
    printf("Pontuacao da partida: %d\n", pontos);
    registrarPartida(id, modo, !perdeu, pontos);
}
