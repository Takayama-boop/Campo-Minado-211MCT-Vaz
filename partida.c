#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "partida.h"
#include "player.h"
#include "utils.h"

#define ARQ_PARTIDAS "partidas.txt"

Partida partidas[MAXPARTIDAS];
int numPartidas = 0;

const char *nomeModo(int modo) {
    switch (modo) {
        case 1: return "5x5";
        case 2: return "8x8";
        case 3: return "10x10";
        default: return "?";
    }
}

int proximoId(void) {
    int maior = 0;
    for (int i = 0; i < numPartidas; i++)
        if (partidas[i].id_partida > maior)
            maior = partidas[i].id_partida;
    return maior + 1;
}

void salvarPartidas(void) {
    FILE *f = fopen(ARQ_PARTIDAS, "w");
    if (!f) {
        printf("Erro ao salvar %s\n", ARQ_PARTIDAS);
        return;
    }
    for (int i = 0; i < numPartidas; i++)
        fprintf(f, "%d; ID de usuário %d; Modo %d;%d; Pontos %d\n", partidas[i].id_partida, partidas[i].id_jogador,
                partidas[i].modo, partidas[i].venceu, partidas[i].pontuacao);
    fclose(f);
}

void carregarPartidas(void) {
    FILE *f = fopen(ARQ_PARTIDAS, "r");
    if (!f) return; 
    Partida p;
    while (numPartidas < MAXPARTIDAS &&
           fscanf(f, " %d; ID de usuário %d; Modo %d;%d; Pontos %d",
                  &p.id_partida, &p.id_jogador,
                  &p.modo, &p.venceu, &p.pontuacao) == 5)
        partidas[numPartidas++] = p;
    fclose(f);
}

void registrarPartida(int id_jogador, int modo, int venceu, int pontuacao) {
    if (numPartidas >= MAXPARTIDAS) {
        printf("Limite de partidas atingido, partida nao registrada.\n");
        return;
    }
    Partida p = { proximoId(), id_jogador, modo, venceu, pontuacao };
    partidas[numPartidas++] = p;
    salvarPartidas();
}

void imprimirPartida(const Partida *p) {
    int i = indiceJogador(p->id_jogador);
    printf("#%-4d | %-20s | %-5s | %-8s | %d pts\n", p->id_partida,
           i >= 0 ? nomeDoJogador(i) : "(removido)", nomeModo(p->modo),
           p->venceu ? "Venceu" : "Perdeu", p->pontuacao);
}

void listarPartidas(void) {
    if (numPartidas == 0) {
        printf("Nenhuma partida registrada.\n");
        return;
    }
    printf("\n--- Partidas ---\n");
    for (int i = 0; i < numPartidas; i++)
        imprimirPartida(&partidas[i]);
}

void buscarPartidasPorJogador(void) {
    int id = lerInt("ID do jogador: ");
    int achou = 0;
    for (int i = 0; i < numPartidas; i++)
        if (partidas[i].id_jogador == id) {
            imprimirPartida(&partidas[i]);
            achou = 1;
        }
    if (!achou)
        printf("Nenhuma partida encontrada para esse jogador.\n");
}

void excluirPartida(void) {
    int id = lerInt("ID da partida a excluir: ");
    for (int i = 0; i < numPartidas; i++)
        if (partidas[i].id_partida == id) {
            for (int j = i; j < numPartidas - 1; j++)
                partidas[j] = partidas[j + 1];
            numPartidas--;
            salvarPartidas();
            printf("Partida excluida.\n");
            return;
        }
    printf("Partida nao encontrada.\n");
}

void removerPartidasDoJogador(int id_jogador) {
    int k = 0;
    for (int i = 0; i < numPartidas; i++)
        if (partidas[i].id_jogador != id_jogador)
            partidas[k++] = partidas[i];
    numPartidas = k;
    salvarPartidas();
}

// Ranking 
typedef struct {
    int id, jogos, vitorias, total;
} Rank;

int compararRank(const void *a, const void *b) {
    const Rank *x = a, *y = b;
    if (y->total != x->total) return y->total - x->total;
    return y->vitorias - x->vitorias;
}

void mostrarRanking(void) {
    Rank jogadores[MAXJOGADORES];
    int numerojogadores = totalJogadores();
    if (numerojogadores == 0) {
        printf("Nenhum jogador cadastrado.\n");
        return;
    }
    for (int i = 0; i < numerojogadores; i++) {
        jogadores[i].id = idDoJogador(i);
        jogadores[i].jogos = jogadores[i].vitorias = jogadores[i].total = 0;
        for (int j = 0; j < numPartidas; j++)
            if (partidas[j].id_jogador == jogadores[i].id) {
                jogadores[i].jogos++;
                jogadores[i].vitorias += partidas[j].venceu;
                jogadores[i].total += partidas[j].pontuacao;
            }
    }

    for (int i = 0; i < numerojogadores - 1; i++) {
        for (int j = i + 1; j < numerojogadores; j++) {
            int trocar = 0;

            if (jogadores[j].total > jogadores[i].total) {
                trocar = 1;
            } else if (jogadores[j].total == jogadores[i].total &&
                       jogadores[j].vitorias > jogadores[i].vitorias) {
                trocar = 1;
            }

            if (trocar) {
                Rank temp = jogadores[i];
                jogadores[i] = jogadores[j];
                jogadores[j] = temp;
            }
        }
    }

    printf("\n--- Ranking ---\n");
    printf("Pos | %-20s | Jogos | Vitorias | Total | Media\n", "Jogador");
    for (int i = 0; i < numerojogadores; i++) {
        double media = jogadores[i].jogos ? (double)jogadores[i].total / jogadores[i].jogos : 0.0;
        printf("%3d | %-20s | %5d | %8d | %5d | %.1f\n", i + 1,
               nomeDoJogador(indiceJogador(jogadores[i].id)), jogadores[i].jogos,
               jogadores[i].vitorias, jogadores[i].total, media);
    }
}
