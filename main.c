#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "player.h"
#include "partida.h"
#include "utils.h"

int main(void) {
    srand((unsigned)time(NULL));
    carregarJogadores();
    carregarPartidas();

    printf("Campo Minado\nÉ necessario ter um ID cadastrado para poder jogar.\n");

    menuPrincipal();

    printf("El Psy Kongroo!\n");
    return 0;
}
