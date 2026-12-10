#include <stdio.h>
#include <string.h>
#include "utils.h"
#include "player.h"
#include "partida.h"
#include "jogo.h"

#define LIMITE 99999

int lerInt(const char *msg) {
    char linha[64];

    while (1) {
        printf("%s", msg);
        if (fgets(linha, sizeof linha, stdin) == NULL)
            return -1;                     

        int i = 0, sinal = 1, digitos = 0;
        long v = 0;

        // pula espacos iniciais
        while (linha[i] == ' ' || linha[i] == '\t') i++;

        //  le o sinais, se houver 
        if (linha[i] == '-')      { sinal = -1; i++; }
        else if (linha[i] == '+') { i++; }

        // converte digito a digito (para se passar do limite) 
        while (linha[i] >= '0' && linha[i] <= '9' && v <= LIMITE) {
            v = v * 10 + (linha[i] - '0');
            digitos++;
            i++;
        }

        // Pula espaços finais
        while (linha[i] == ' ' || linha[i] == '\t') i++;

        // validações finais
        if (digitos == 0 || (linha[i] != '\n' && linha[i] != '\0')) {
            printf("Entrada invalida, digite apenas um numero.\n");
            continue;
        }
        if (v > LIMITE) {
            printf("Numero fora do intervalo permitido.\n");
            continue;
        }
        return (int)(sinal * v);
    }
}

void lerString(const char *msg, char *dest, int tam) {
    printf("%s", msg);
    if (fgets(dest, tam, stdin) == NULL) {
        dest[0] = '\0';
        return;
    }
    dest[strcspn(dest, "\r\n")] = '\0';
}

void menuJogadores(void) {
    int escolher;
    do {
        escolher = lerInt("\n--- Jogadores ---\n1 - Cadastrar\n2 - Listar\n3 - Buscar\n"
                    "4 - Alterar\n5 - Excluir\n0 - Voltar\n> ");
        switch (escolher) {
            case 1: cadastrarJogador(); break;
            case 2: listarJogadores();  break;
            case 3: buscarJogador();    break;
            case 4: alterarJogador();   break;
            case 5: excluirJogador();   break;
            case 0: case -1: break;
            default: printf("Opcao invalida!\n");
        }
    } while (escolher != 0 && escolher != -1);
}

void menuPartidas(void) {
    int escolher;
    do {
        escolher = lerInt("\n--- Partidas ---\n1 - Listar todas\n2 - Buscar por jogador\n"
                    "3 - Excluir partida\n0 - Voltar\n> ");
        switch (escolher) {
            case 1: listarPartidas();           break;
            case 2: buscarPartidasPorJogador(); break;
            case 3: excluirPartida();           break;
            case 0: case -1: break;
            default: printf("Opcao invalida!\n");
        }
    } while (escolher != 0 && escolher != -1);
}

void menuPrincipal(void) {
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
}
