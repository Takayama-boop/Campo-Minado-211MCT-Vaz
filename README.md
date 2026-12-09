# Campo-Minado-211MCT-Vaz

## Campo Minado

## Integrantes
- Vitor da Silva Vaz

## Descrição do sistema
É um Campo Minado simples, com sistema de gerenciamento de arquivos, ranking, jogadores e partidas. Possui um total de 3 modos: 5x5, 8x8 e 10x10. Utiliza um sistema de pseudoaleatorização para sortear a posição das bombas. O sistema informa quantas bombas há ao redor da casa revelada, mas não há como demarcar as minas. A linguagem utilizada é C.

## Como compilar e executar
O ambiente usado foi o OnlineGDB. Para compilar o código, deve-se ir ao campo "Language" e selecionar C. Depois, deve-se pressionar "Ctrl+M" no teclado para adicionar os arquivos.

Os arquivos de cabeçalho (headers) devem ter a extensão `.h`, sendo eles: `datatypes`, `player`, `jogo`, `partida`, `tabuleiro` e `utils`.

Os arquivos de programa devem ter a extensão `.c`, sendo eles: `main`, `player`, `jogo`, `partida`, `tabuleiro` e `utils`.

São 12 arquivos ao todo (6 `.h` e 6 `.c`).

Após isso, basta rodar o programa normalmente.

## Módulos do projeto
| Arquivo | Responsabilidade |
|---------|------------------|
| main.c | Carrega os dados e chama as funções para iniciar o programa |
| datatypes.h | Organiza as structs de todos os módulos e gerencia as constantes compartilhadas |
| jogador.h / jogador.c | Gerencia as informações de usuário (cadastrar, excluir, buscar, listar e alterar) e grava em arquivo `.txt` para reutilizar após o reinício do programa |
| partida.h / partida.c | Gerencia as informações das partidas (número da partida, listagem, busca e exclusão), calcula o ranking dos jogadores e grava em arquivo `.txt` |
| tabuleiro.h / tabuleiro.c | Cria a visualização do tabuleiro, usa a pseudoaleatorização para colocar as bombas, calcula quantas bombas há em volta de uma casa e revela as casas |
| jogo.h / jogo.c | Controla o fluxo de uma partida (jogadas, vitória e derrota) e calcula a pontuação: 10 × modo (1, 2 ou 3) por casa segura revelada, mais o bônus de vitória |
| utils.h / utils.c | Gerencia a leitura de dados do usuário e os menus de jogadores e partidas |

## Principais structs utilizadas
As structs são definidas em `datatypes.h`.

- **Partida**: guarda o ID da partida, o ID do jogador que a iniciou, o modo de jogo (que define o tamanho do tabuleiro), se o jogador venceu ou perdeu e a pontuação feita.
- **Jogador**: guarda o ID do jogador (necessário para iniciar uma partida) e o nome do usuário, usado para busca, exclusão, listagem e alteração.
- **Tabuleiro**: guarda o tamanho do tabuleiro, o total de bombas (que varia conforme o modo), a quantidade de casas reveladas e duas matrizes: uma com a posição das bombas e outra com as casas já reveladas. O módulo `tabuleiro.c` usa essa struct para sortear as bombas, contar as bombas vizinhas e exibir o tabuleiro.

## Principais funções
| Função | Onde é encontrada | O que faz no código |
|--------|-------------------|---------------------|
| lerInt | utils.c | Lê um número com `fgets` e valida a entrada; retorna -1 em caso de EOF |
| lerString | utils.c | Lê uma linha de texto e remove o `\n` |
| cadastrarJogador | jogador.c | Cadastra um jogador com ID único e nome não vazio |
| buscarJogador | jogador.c | Busca por parte do nome, ignorando maiúsculas e minúsculas |
| alterarJogador / excluirJogador | jogador.c | Altera o nome ou remove o jogador (e as partidas dele) |
| salvarJogadores / carregarJogadores | jogador.c | Gravam e leem `jogadores.txt` |
| iniciarTabuleiro | tabuleiro.c | Define o tamanho e o número de minas pelo modo e sorteia as minas |
| contarVizinhas | tabuleiro.c | Conta as minas nas 8 casas vizinhas |
| revelar | tabuleiro.c | Revela uma casa e, se ela tiver 0 minas vizinhas, abre as vizinhas recursivamente; retorna quantas casas abriu |
| exibirTabuleiro | tabuleiro.c | Desenha o tabuleiro, mostrando ou não as minas |
| jogar | jogo.c | Executa uma partida completa e registra o resultado |
| registrarPartida | partida.c | Cria a partida com ID automático e salva em arquivo |
| listarPartidas / buscarPartidasPorJogador / excluirPartida | partida.c | Consulta e exclusão de partidas |
| removerPartidasDoJogador | partida.c | Apaga todas as partidas de um jogador excluído |
| mostrarRanking | partida.c | Soma os pontos de cada jogador e ordena o ranking |
| menuPrincipal / menuJogadores / menuPartidas | utils.c | chamam as principais funções do programa (escolha para opções de gerenciamento de arquivos |

## Arquivos utilizados para armazenamento
O código faz uso de dois arquivos:

- `jogadores.txt`: guarda o ID e o nome de cada jogador.
- `partidas.txt`: guarda o ID da partida (o número dela), o ID do usuário que jogou, o modo de jogo escolhido, se venceu ou perdeu (0 para perdeu e 1 para venceu) e a pontuação feita.

## Regras de negócio implementadas
As principais regras do jogo são:

- **Pontuação**: multiplica-se o modo escolhido por 10 e depois pelo número de casas seguras reveladas. Exemplo: escolho o modo 1 (5x5) e revelo 5 casas, então 1 × 10 × 5 = 50 pontos. Se o jogador vencer, ganha ainda um bônus de 100 × modo. A pontuação máxima de cada modo é 300, 1280 e 2850.
- **Vitória e derrota**: vence quem revela todas as casas seguras e perde quem escolhe uma casa com bomba. Os pontos das casas já reveladas são mantidos.
- **Cadastro obrigatório**: só é possível iniciar uma partida após criar um ID, para que haja uma organização dos arquivos.
- **Ranking**: ordenado pela pontuação total de cada jogador, com desempate pelo número de vitórias.

## Principais decisões tomadas durante o desenvolvimento
A primeira decisão foi entender como seria feito todo o gerenciamento de structs e funções (exclusão, alteração, salvamento de ID etc.), afinal, isso era o alicerce do trabalho. Para ficar mais fácil de entender, decidi organizar as structs principais pelo que cada uma desempenharia dentro do programa (listar partidas fica em `partida.c`, criação de ID do usuário fica em `jogador.c`, e assim por diante).

A segunda decisão foi como fazer o sorteio das bombas dentro do tabuleiro. Poderia ser feito de forma manual, deixando as bombas em posições pré-determinadas, mas isso iria um pouco contra a proposta dada ao projeto. Então foi decidido usar uma lógica de pseudoaleatorização, criando uma **seed** (semente) a partir da hora atual no início do programa, para determinar a posição em que cada bomba seria colocada. Para evitar bombas repetidas, foi aplicado um **if** dentro do laço: se o sorteio cair em uma casa que já tem bomba, ele sorteia novamente sem alterar a quantidade de bombas que ainda podem ser colocadas.

A terceira decisão está ligada à dificuldade da segunda: entender como revelar o tabuleiro visualmente para o usuário e como atender ao requisito de ele saber quantas minas há ao redor da casa revelada. Isso foi mais simples que o anterior, pois já havia um caminho andado e entendido com a decisão anterior, sendo necessário apenas o uso de matrizes.

A quarta decisão foi mais uma falha na criação do programa, que exigiu compreensão e refinamento nas partes que gerenciavam os arquivos. O programa precisa iniciar criando um ID e um nome de usuário, e eles precisam ficar salvos para serem carregados após o reinício do programa, mas isso não estava ocorrendo ou os jogadores estavam sendo duplicados. A decisão foi trocar o modo `"a"` (append) na abertura do arquivo, em `FILE *f = fopen(ARQ_JOGADORES, "a");`, pelo modo `"w"` (write). Assim, em vez de acrescentar ao final do arquivo a lista inteira de jogadores a cada cadastro, a função `salvarJogadores` reescreve o arquivo uma única vez com o estado atual da lista.

A quinta decisão foi como gerir a entrada de dados e definir o fim da leitura dos arquivos. Para isso, foi necessário usar o `fgets` no funcionamento do `lerInt`, tratando também o fim da entrada (EOF).

A sexta e última decisão foi o funcionamento da modularização. Nela, todas as estruturas foram separadas em módulos, ficando junto de cada um as structs definidas na primeira decisão.

## Registro do uso de ferramentas de IA
Foi utilizado como IA principalmente o Claude AI para gerar partes do código. Os principais pontos em que foi usado para gerar código foram a modularização, a compreensão de como funcionava o gerenciamento de arquivos (a quarta decisão, onde estava dando erro) e os ajustes nas opções de entrada. Também foi utilizado para compreender conceitos importantes, como o motivo de usar `static` em certas funções e como usar matrizes de forma eficaz para a criação e a revelação do tabuleiro; nessa parte, o resultado foi uma mescla do código do Claude com o que já havia sido feito.

Também foi utilizado o Gemini, mas em escala menor, apenas para visualizar o código já feito com o Claude e obter explicações sobre como melhorar o desempenho e quais tarefas ainda precisavam ser cumpridas dentro do código, como exclusão e alteração de registros e como fazê-las funcionar.

Em resumo, o Claude AI foi usado para gerar código e resolver problemas no código escrito por mim (chaves fora do lugar e lógica), enquanto o Gemini foi um apoio para explicações sobre a lógica do código e o funcionamento de certas funções, como `fgets`, `srand` e `lerString`.
