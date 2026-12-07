==========================================================
  DCC199 - Algoritmos | Trabalho Prático
  Proposta escolhida: 3.3 - Corrida no Terminal
==========================================================

INTEGRANTES
- Arthur Maffeo Mayrink Neiva - 202635016
- Arthur Francisco Lopes Homem - 202635015
- Álvaro José - 202676001


COMPILAÇÃO
Na pasta do projeto, execute:

    g++ -std=c++17 corridaTerminal.cpp -o corridaTerminal


EXECUÇÃO
O programa deve ser executado na mesma pasta dos arquivos
config.txt, pista1.txt, pista2.txt e pista3.txt.

- Linux / macOS:  ./corridaTerminal
- Windows:        corridaTerminal.exe


ARQUIVOS
- corridaTerminal.cpp : código-fonte.
- config.txt          : combustível inicial e quantidade recuperada
                        por cada F. Formato:
                            combustivel_Inicial 30
                            combustivel_Recarga 15
- pista1.txt          : pista do nível Fácil.
- pista2.txt          : pista do nível Médio.
- pista3.txt          : pista do nível Difícil.

Cada pista tem 8 linhas por 50 colunas.


COMO JOGAR
1. Escolha a dificuldade digitando 1, 2 ou 3.
2. Mova o carro com W (cima), A (esquerda), S (baixo) e
   D (direita), apertando Enter após cada tecla. Maiúsculas e
   minúsculas são aceitas.
3. O objetivo é chegar à linha de chegada (E) sem bater em
   obstáculos e sem ficar sem combustível.

LEGENDA:  C carro   # obstáculo   F combustível   $ moeda   E chegada


FUNCIONALIDADES IMPLEMENTADAS
- Três níveis de dificuldade (Fácil, Médio e Difícil), cada um
  com uma pista diferente. A dificuldade aumenta com a
  quantidade de obstáculos e diminui com a quantidade de
  combustíveis (F) espalhados pela pista.
- Movimentação por W, A, S e D. O carro não consegue sair dos
  limites da pista.
- Cada movimento válido consome 1 unidade de combustível.
- Ao passar por um F, o valor de recarga definido no config.txt
  (15) é somado ao combustível atual, e o F some do mapa.
- Ao passar por uma moeda ($), a pontuação aumenta em 1 e a
  moeda some do mapa.
- O mapa, o combustível e a pontuação são exibidos a cada
  jogada.
- O jogo termina ao chegar ao E (vitória), ao bater em um
  obstáculo ou ao ficar sem combustível. Ao final, são exibidas
  a mensagem do resultado e a pontuação final.
- Validação de entradas: tecla inválida e opção de dificuldade
  inválida são recusadas com mensagem de erro.
- Se o config.txt ou a pista escolhida não puderem ser abertos,
  o programa exibe uma mensagem de erro e encerra.
  - Cronômetro: o tempo decorrido da partida (minutos:segundos) é exibido no
  cabeçalho e atualizado a cada jogada. Ao final, é mostrado o
  tempo total de jogo e, em caso de vitória, o recorde de menor
  tempo daquele nível.


DECISÕES DE IMPLEMENTAÇÃO
- Bater em um obstáculo (#) encerra a partida (regra adicional
  adotada pelo grupo).
- A recarga de combustível é somada ao que já existe no tanque,
  em vez de substituí-lo.
- No lugar de um único pista.txt, o jogo usa pista1.txt,
  pista2.txt e pista3.txt, um arquivo por nível de dificuldade.
- A última coluna de todas as pistas é formada inteiramente pela
  chegada (E).
- A posição inicial do carro é lida do próprio arquivo da pista
  (caractere C).
- Após a passagem do carro, a posição fica vazia (espaço).


LIMITAÇÕES
- Gostaríamos de ter feito uma pista que se move automaticamente
  e um jogo que não exigisse apertar Enter a cada jogada.
  Entretanto, isso exigiria uma biblioteca específica de cada
  sistema operacional, o que fugiria do proposto no trabalho e
  mudaria a estrutura do código em função dessa biblioteca.
- As pistas precisam ter exatamente 8 linhas de 50 caracteres.
  Arquivos com outro tamanho não são lidos corretamente.
  
** O corrida2.cpp apresenta a ideia de como gostaríamos de ter feito o trabalho, com essas funcionalidades extras.

TESTES REALIZADOS

1) Caso usual - vencer a partida (nível Fácil)
   Entrada: dificuldade 1. Carro conduzido até o E, passando por
   moedas e por um F.
   Resultado: a gasolina caiu 1L a cada movimento, subiu 15L ao
   passar pelo F, a pontuação aumentou a cada moeda e foram
   exibidos "Parabens! Voce chegou ao final da pista!" e a
   pontuação final.

2) Entrada inválida / situação excepcional
   a) Na escolha de dificuldade foram digitados 7 e depois x.
      Resultado: "Opção inválida! Digite 1, 2 ou 3:" e o programa
      pediu a opção novamente.
   b) Durante o jogo foi digitada a tecla x.
      Resultado: "Tecla invalida! Use 'W', 'A', 'S', 'D'" e o
      carro não se moveu.
   c) O programa foi executado sem o config.txt na pasta.
      Resultado: "Erro ao ler config.txt" e o programa encerrou.
   d) O programa foi executado sem o pista3.txt e foi escolhida a
      dificuldade 3.
      Resultado: "Erro ao abrir pista3.txt" e o programa encerrou.

3) Caso de fronteira - bordas da pista (nível Fácil)
   Entrada: com o carro na coluna 0 (posição inicial), tecla A.
   Depois, W quatro vezes até a linha 0 e mais um W.
   Resultado: com A na coluna 0, o carro não se moveu e a gasolina
   continuou em 30L. Os quatro W levaram o carro à linha 0
   (gasolina 26L). O quinto W, contra a borda de cima, não moveu o
   carro e a gasolina continuou em 26L.