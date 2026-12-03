#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jogador.h"
#include "partida.h"
#include "jogo.h"
#include "utils.h"

int main(void) {
    srand((unsigned)time(NULL));
    carregarJogadores();
    carregarPartidas();

    printf("Campo Minado\nÉ necessario ter um ID cadastrado para poder jogar.\n");

    int escolher;
    do {
        escolher = lerInt("\n--- Menu Principal ---\n1 - Jogar\n2 - Jogadores\n"
                    "3 - Partidas\n4 - Ranking\n0 - Sair\n> ");
        switch (escolher) {
            case 1: jogar();          break;
            case 2: menuJogadores();  break;
            case 3: menuPartidas();   break;
            case 4: mostrarRanking(); break;
            case 0: case -1: break;
            default: printf("Opcao invalida!\n");
        }
    } while (escolher != 0 && escolher != -1);

    printf("El Psy Kongroo!\n");
    return 0;
}