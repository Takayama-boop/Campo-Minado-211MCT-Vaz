#ifndef UTILS_H
#define UTILS_H

/* Lê um inteiro com segurança. Retorna -1 se a entrada terminar (EOF). */
int lerInt(const char *msg);
/* Lê uma linha de texto (sem o '\n') em dest, com no máximo tam-1 caracteres. */
void lerString(const char *msg, char *dest, int tam);

/* Menu principal (jogar, jogadores, partidas, ranking). Repete ate escolher 0 (ou EOF). */
void menuPrincipal(void);
/* Submenu de jogadores (CRUD). Repete ate escolher 0 (ou EOF). */
void menuJogadores(void);
/* Submenu de partidas (listar, buscar, excluir). Repete ate escolher 0 (ou EOF). */
void menuPartidas(void);

#endif
