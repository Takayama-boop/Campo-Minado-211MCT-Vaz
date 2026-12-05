# Campo-Minado-211MCT-Vaz

# Campo Minado

## Integrantes
  - Vitor da Silva Vaz

## Descrição do sistema
  É um campo minado simples, com sistema de gerenciamento de arquivos, ranks, jogadores e partidas. Possui um total de 3 modos, sendo ele 5x5,8x8 e 10x10. Utiliza um sistema de pseudoaleatorização para sortear a casa das bombas. o sistema informa quantas bombas a ao redor da casa, mas não há como demarcar as minas. O tipo de linguagem é C

## Como compilar e executar
  O ambiente usado foi o OnlineGDB, e para compilar o codigo deve ir aonda está escrito "language" e colocar C. Após fazer isso, deve clicar "Ctrl+M" no teclado para adicionar os arquivos. Os arquivos de cabeçalho (Headers) devem ter o .h no final, sendo eles: datatyeps, jogador, jogo, partida, tabuleiro, utils. E os arquivos de programa devem ter o .c, sendo eles: main, jogador, partida, jogo, tabuleiro, utils. Apos isso apenas rode o programa normalmente

## Módulos do projeto
| Arquivo | Responsabilidade |
| main.c | Menu principal e onde chama todas as funções para iniciar o programa |

| Datatypes | Organizar as structs de todas as funções e gerenciar as constantes compartilhadas |

| jogador.h/jogador.c | Gerencia as informações de usuário (cadastras, excluir, buscar, listar, alterar) e grava em arquivo .txt para utilizar novamente após o reinicio do programa |

| partida.h/partida.c | Gerencia as informações sobre o que ocorreu na partida (Numero da partida, listagem, busca, exclusão, calculo de ranking daquela partida) e grava em arquivo .txt |

| tabuleiro.h/tabuleiro.c | Cria a visualização do tabuleiro, usa a pseudoaleatorização para colocar as bombas e declarar quantas há em volta de uma casa revelada, além de revela-las |

| jogo.h/jogo.c | Cria um fluxo de partidas, mostrando jogadas (vitória/derrota) e calculo de pontuação (baseado no modo (1,2,3) vezes 10 multiplicado pelo numero de casas livres de bombas |

| utils.h/utils.c | Gerencia a leitura de dados do usuário, alem de gerenciar as funções de escolha do menu principal |

## Principais structs utilizadas
  As principais structs utilizadas são definidas nos dataypes.h, sendo elas: partida(.h/.c) declara a pontuação da daquela partida, modo de jogo (tamanho do tabuleiro), se venceu ou perdeu e quem foi o jogador que iniciou aquela partida; jogador(.h/.c) declara o id do jogador (para poder iniciar a partida) e o nome do usuario para busca, exclusão, listagem e alteração; tabueleiro(.h/.c) é quem define o sorteio de bombas nas casas vizinhas, define o maximo de bombas que pode ter por tamanho de tabuleiro e tambem revela a estrutura visual do tabuleiro.

## Principais funções
| Função | Aonde é encontrado | | Faz o que no código |

| lerInt |	utils.c	| Lê um número com fgets e valida a entrada; retorna -1 em caso de EOF |

| lerString	| utils.c	| Lê uma linha de texto e remove o \n |

| cadastrarJogador	|jogador.c	| Cadastra um jogador com ID único e nome não vazio |

| buscarJogador	|jogador.c	| Busca por parte do nome, ignorando maiúsculas e minúsculas |

| alterarJogador / excluirJogador	| jogador.c	| Altera o nome ou remove o jogador (e as partidas dele) |

| salvarJogadores / carregarJogadores	| jogador.c	| Gravam e leem jogadores.txt |

| iniciarTabuleiro	| tabuleiro.c	| Define tamanho e número de minas pelo modo e sorteia as minas |

| contarVizinhas	| tabuleiro.c	| Conta as minas nas 8 casas vizinhas |

| revelar |	tabuleiro.c	| Revela uma casa e, se ela tiver 0 minas vizinhas, abre as vizinhas recursivamente; retorna quantas casas abriu |
| exibirTabuleiro	| tabuleiro.c	| Desenha o tabuleiro, mostrando ou não as minas |

| jogar | 	jogo.c	| Executa uma partida completa e registra o resultado | 

| registrarPartida	| partida.c	| Cria a partida com ID automático e salva em arquivo |

| listarPartidas / buscarPartidasPorJogador / excluirPartida |	partida.c | 	Consulta e exclusão de partidas |

| removerPartidasDoJogador	| partida.c	| Apaga todas as partidas de um jogador excluído |

| mostrarRanking	| partida.c	| Soma os pontos de cada jogador e ordena o ranking |


## Arquivos utilizados para armazenamento
  O codigo faz uso dos arquivos de: jogadores.txt, onde guarda ID e nome; E partidas.txt, que salva os arquivos de ID da partida (qual o número da partida), o ID do usuário que jogou a partida, Modo de jogo escolhido, se venceu ou perdeu (0 para perdeu 1 para ganhou) e a pontuação feita
  
## Regras de negócio implementadas
  As principais regras do jogo são:
  Pontuação, você multiplica o modo que você escolheu por 10 e mkultiplica o número de casas que você revelou. Ex: escolho o modo 1 (5x5), multiplico por 10, depois multiplico pelo toal de casas que revelei, que vamos supor ser 5, ficaria 1x10x5= 50 pontos. Se você vencer o modo ganha 100 pontos adicionais. A maxima pontuação de cada modo são 300, 1280 e 2850.
  Você só pode iniciar uma partida após criar um ID, para que haja uma organização dos arquivos.
  
## Principais decisões tomadas durante o desenvolvimento
  A primeira decisão foi entender como poderia ser feito todo o gerenciamento de strucs e funções (exclusão, alteração, salvamento de ID etc), afinal, isso era o alicerce do trabalho. Então, para ficar mais facil de entender, decidi organizar as structs principais por o que ela desempenharia dentro do programa (listar partidas deve ficar em partida.c, criação de ID do usuário deve ficar em jogador.c e por assim vai).
  A segunda decisão foi como poderia ser feito o sorteio das bombas dentro do tabuleiro. Poderia ser feito de forma manual, deixando as bombas em posições pré-determinadas, contudo, isso iria um pouco contra a proposta dada ao projeto. Então foi decidido usar uma lógica de pseudoaleátorização, onde seria criado uma **SEED** para então usar a data do inicio do programa para determinar a posição em que a bomba seria colocada. Então, a melhor solução foi aplicar um **IF** para que caso a bomba caia em um local com bomba ele "reinicie" o **IF** sem alterar o número de bombas que ainda podem ser colocadas.
  A terceira decisão se encaixa também na dificuldade da segunda, entender como seria possivel revelar o tabuleiro visual para o usuário e como atender ao requisito de ele saber onde tem minas - saber quantas minas há envolta da casa revelada -. Isso foi mais simples que o anterior, sendo necessário apenas o uso de matrizes para auxiliar nesta parte.
  A quarta decisão foi mais uma falha na criação do programa, sendo necessário a compreensão e refinamento nas partes onde gerenciava os arquivos. O que ocorreu nesta tomada de decisão foi simples,o programa precisa iniciar criando um ID e nome de usuário, e ficar salvo para iniciar após o reinicio do programa, mas isso não estava ocorrendo ou estava duplicando. A decisão foi mudar o "a" (append) na abertura dos arquivos - o **FILE *f = fopen(ARQ_JOGADORES, "a");** - para o "w" (write). Então, ao inves de ficar lendo um vetor inteiro várias vezes a cada criação, ele vai ler apenas uma e reescrever o que ele ler na função de salvarjogadores.
  A quinta decisão foi como gerir a entrada de dados e definir o fim da leitura dos arquivos. Para isso, foi necessário utilizar de variáveis como o o fgets para gerir o funcionamento do LerInt.
  A sexta decisão tomada, e ultima, foi o funcionamento da modularização. Nela, foi separado todas as estruturas, deixando junto de cada as structs formadas na primeira decisão.
  
## Registro do uso de ferramentas de IA
  Foi se utilizado o Claude ai para gerar partes do codigo. Os principais pontos onde ele foi usado para gerar o codigo foi na modularização, compreender como funcionava o gerenciamento de arquivos - a quarta decisão onde estava dando erro -, e também os ajustes nas opções de entrada. Também foi utilizado para compreender conceitos importantes sobre como o por que usar static em certas funções, como seria utilizado as matrizes eficazes para criação e revelação do tabuleiro - nesta parte, foi uma mescla do código do Claude com o que já havia sido feito -. Também foi feito uso de Gemini, mas esse em escala menor e apenas para visualização do codigo já feito do claude e explicações sobre como poderia ser melhorado o desempenho e principais tarefas para ainda serem cumpridas dentro do código - como exclusão e alteção de arquivos e como os faria funcionarem -. Em resumo, o Claude ai foi usado para geramento de códigos e resoluções de problemas no código escrito por mim - problemas de chaves fora do lugar e lógica -, já o Gemini foi um apoio para explicações sobre a lógica do código e como certas funções funcionavam - fgets, srand, LerStrings etc -.
