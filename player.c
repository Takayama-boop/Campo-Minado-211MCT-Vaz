#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "player.h"
#include "partida.h"
#include "utils.h"

#define ARQ_JOGADORES "jogadores.txt"

static Jogador jogadores[MAXJOGADORES];
static int numJogadores = 0;

int indiceJogador(int id) {
    for (int i = 0; i < numJogadores; i++)
        if (jogadores[i].id == id)
            return i;
    return -1;
}

int totalJogadores(void) { return numJogadores; }
int idDoJogador(int indice) { return jogadores[indice].id; }
const char *nomeDoJogador(int indice) { return jogadores[indice].nome; }

void salvarJogadores(void) {
    FILE *f = fopen(ARQ_JOGADORES, "w");
    if (!f) {
        printf("Erro ao salvar %s\n", ARQ_JOGADORES);
        return;
    }
    for (int i = 0; i < numJogadores; i++)
        fprintf(f, "%d;%s\n", jogadores[i].id, jogadores[i].nome);
    fclose(f);
}

void carregarJogadores(void) {
    FILE *f = fopen(ARQ_JOGADORES, "r");
    if (!f) return;  /* primeira execucao */
    char linha[128];
    while (numJogadores < MAXJOGADORES && fgets(linha, sizeof linha, f)) {
        Jogador j;
        if (sscanf(linha, "%d;%49[^\r\n]", &j.id, j.nome) == 2)
            jogadores[numJogadores++] = j;
    }
    fclose(f);
}

static void limparNome(char *nome) {
    for (char *p = nome; *p; p++)
        if (*p == ';') *p = ' ';   /* ';' e o separador do arquivo */
}

void cadastrarJogador(void) {
    if (numJogadores >= MAXJOGADORES) {
        printf("Limite de jogadores atingido.\n");
        return;
    }
    int id = lerInt("Digite o ID escolhido: ");
    if (id < 0 || indiceJogador(id) >= 0) {
        printf("ID invalido ou ja existente!\n");
        return;
    }
    Jogador j;
    j.id = id;
    lerString("Digite seu nome: ", j.nome, NOME);
    limparNome(j.nome);
    if (j.nome[0] == '\0') {
        printf("Nome nao pode ser vazio.\n");
        return;
    }
    jogadores[numJogadores++] = j;
    salvarJogadores();
    printf("Jogador cadastrado!\n");
}

void listarJogadores(void) {
    if (numJogadores == 0) {
        printf("Nenhum jogador cadastrado.\n");
        return;
    }
    printf("\n--- Jogadores ---\n");
    for (int i = 0; i < numJogadores; i++)
        printf("%d - %s\n", jogadores[i].id, jogadores[i].nome);
}

static int contem(const char *texto, const char *trecho) {
    /* busca por trecho ignorando maiusculas/minusculas */
    size_t n = strlen(trecho);
    for (size_t i = 0; texto[i]; i++) {
        size_t k = 0;
        while (k < n && texto[i + k] &&
               tolower((unsigned char)texto[i + k]) == tolower((unsigned char)trecho[k]))
            k++;
        if (k == n) return 1;
    }
    return 0;
}

void buscarJogador(void) {
    char termo[NOME];
    lerString("Buscar por nome (ou parte dele): ", termo, NOME);
    int achou = 0;
    for (int i = 0; i < numJogadores; i++)
        if (contem(jogadores[i].nome, termo)) {
            printf("%d - %s\n", jogadores[i].id, jogadores[i].nome);
            achou = 1;
        }
    if (!achou)
        printf("Nenhum jogador encontrado.\n");
}

void alterarJogador(void) {
    int i = indiceJogador(lerInt("ID do jogador a alterar: "));
    if (i < 0) {
        printf("Jogador nao encontrado.\n");
        return;
    }
    printf("Nome atual: %s\n", jogadores[i].nome);
    char novo[NOME];
    lerString("Novo nome: ", novo, NOME);
    limparNome(novo);
    if (novo[0] == '\0') {
        printf("Nome vazio, nada foi alterado.\n");
        return;
    }
    strcpy(jogadores[i].nome, novo);
    salvarJogadores();
    printf("Jogador alterado!\n");
}

void excluirJogador(void) {
    int id = lerInt("ID do jogador a excluir: ");
    int i = indiceJogador(id);
    if (i < 0) {
        printf("Jogador nao encontrado.\n");
        return;
    }
    for (int j = i; j < numJogadores - 1; j++)
        jogadores[j] = jogadores[j + 1];
    numJogadores--;
    salvarJogadores();
    removerPartidasDoJogador(id);   
    printf("Jogador e suas partidas foram excluidos.\n");
}