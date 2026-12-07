#include <iostream>
#include <fstream>
#include <cstring>

// Bibliotecas pra ler uma tecla SEM precisar apertar Enter e pra esperar alguns milissegundos.
// Cada sistema operacional tem a sua, entao o #ifdef escolhe a certa na hora de compilar.
#ifdef _WIN32
    #include <conio.h>   // Windows: _kbhit() (alguma tecla foi apertada?) e _getch() (qual tecla?)
    #include <windows.h> // Windows: Sleep() (esperar)
#else
    #include <termios.h> // Mac e Linux: configurar o terminal pra nao esperar o Enter
    #include <unistd.h>  // Mac e Linux: read() (ler tecla) e usleep() (esperar)
#endif

#define  LINHA 8
#define  COLUNA 50
#define  VISAO 25 // quantas colunas da pista aparecem na tela de cada vez
#define  ALTURA (LINHA + 3) // linhas que a imprimePista ocupa: cabecalho + borda + 8 linhas da pista + borda

using namespace std;


struct Carro {
    //criamos uma struct pro carro, para definir as propriedades dele durante o jogo
    int combustivel = 0;
    int pontos = 0;
    int linha = 4;
    int coluna = 0; // coluna do carro NA TELA. So muda quando o jogador aperta A ou D
    int deslocamento = 0; // quantas colunas a pista ja andou pra esquerda
    int combustivel_recarga = 0;
    bool chegou = false; // chegou fica false por padrao, pro jogo rodar
    bool bateu = false; // fica true se o carro bater em algum obstáculo
};


// ===================== Funcoes do terminal =====================

void preparaTerminal() { // faz o terminal entregar cada tecla na hora, sem esperar o Enter
#ifdef _WIN32
    // No Windows o _getch() ja le sem Enter. So ativamos os codigos \033 (usados pra redesenhar a tela) e os acentos.
    HANDLE saida = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo;
    GetConsoleMode(saida, &modo);
    SetConsoleMode(saida, modo | 0x0004);
    SetConsoleOutputCP(65001);
#else
    termios config;
    tcgetattr(0, &config);              // pega a configuracao atual do terminal (0 = teclado)
    config.c_lflag &= ~(ICANON | ECHO); // desliga o "esperar Enter" (ICANON) e o "mostrar a tecla" (ECHO)
    config.c_cc[VMIN] = 0;              // o read() nao fica parado esperando uma tecla
    config.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &config);     // aplica a configuracao nova
#endif
}

void restauraTerminal() { // devolve o terminal ao normal quando o jogo acaba
#ifndef _WIN32
    termios config;
    tcgetattr(0, &config);
    config.c_lflag |= (ICANON | ECHO); // liga de novo o Enter e o mostrar a tecla
    tcsetattr(0, TCSANOW, &config);
#endif
}

void esperaMs(int ms) { // pausa o programa por alguns milissegundos
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000); // usleep usa microssegundos (1 ms = 1000 us)
#endif
}

char lerTecla() { // devolve 'w', 'a', 's' ou 'd' se uma dessas foi apertada; senao devolve 0 (e o jogo segue)
    char tecla = 0;

#ifdef _WIN32
    if(_kbhit()) {
        tecla = _getch();
    }
#else
    read(0, &tecla, 1); // se nenhuma tecla foi apertada, tecla continua 0
#endif

    if(tecla >= 'A' && tecla <= 'Z') {
        tecla = tecla + ('a' - 'A'); // Vai converter maiúscula pra minúscula
    }

    if(tecla != 'w' && tecla != 'a' && tecla != 's' && tecla != 'd') {
        return 0; // qualquer outra tecla e ignorada
    }

    return tecla;
}


// ===================== Leitura dos arquivos =====================

bool lerConfig(Carro &carro) { //função que lê o arquivo config.txt e define os paramêtros de combustível
    ifstream arq("config.txt");
    if (!arq.is_open()) { // método que verifica se o arquivo foi realmente aberto
        return false;
    }

    char lixo[100];
    arq >> lixo >> carro.combustivel; // lê do arquivo, guarda o texto no vetor de caractere e o número na variável que desejamos
    arq >> lixo >> carro.combustivel_recarga;

    if (arq.fail()) { // método que checa se a leitura foi feita corretamente (mesmo tipo da variável/conteúdo vazio)
        arq.close();
        return false;
    }

    arq.close();
    return true;
}

bool lerPista(char pista[][COLUNA], Carro &carro, const char nomeArquivo[]){
    ifstream arq(nomeArquivo);
    if (!arq.is_open()) {
        return false;
    }

    for (int i = 0; i < LINHA; i++) {
        for (int j = 0; j < COLUNA; j++) {
            arq.get(pista[i][j]);
            if (pista[i][j] == 'C') { // achou o carro: guarda a posicao dele
                carro.linha = i;
                carro.coluna = j;
                pista[i][j] = ' '; // o carro e desenhado separado (na imprimePista), entao tiramos o C da matriz
            }
        }
        arq.ignore(10000, '\n');
    }

    arq.close();
    return true;
}


// ===================== Regras do jogo =====================

char celula(char pista[][COLUNA], int linha, int coluna) { // o que tem nessa posicao da pista?
    if(coluna >= COLUNA) {
        return ' '; // depois da chegada a pista acabou: e espaco vazio
    }
    return pista[linha][coluna];
}

void verificaPosicao(Carro &carro, char pista[][COLUNA]) { // ve o que esta embaixo do carro

    // Posicao do carro na pista inteira = quanto a pista ja andou + coluna do carro na tela
    int colunaNaPista = carro.deslocamento + carro.coluna;
    char c = celula(pista, carro.linha, colunaNaPista);

    if(c == '#') {
        carro.bateu = true; // bateu num obstaculo: o jogo acaba
    }

    if(c == 'E') {
        carro.chegou = true; // chegou ao final: o jogo acaba
    }

    if(c == 'F') {
        carro.combustivel += carro.combustivel_recarga;
        pista[carro.linha][colunaNaPista] = ' '; // o F some do mapa
    }

    if(c == '$') {
        carro.pontos++;
        pista[carro.linha][colunaNaPista] = ' '; // a moeda some do mapa
    }
}

void validaMovimentoCarro(Carro &carro, char pista[][COLUNA], char tecla) { // move o carro na tela, se nao sair da tela

    int linhaNova = carro.linha;
    int colunaNova = carro.coluna;

    switch(tecla) {
        case 'w': linhaNova--;  break;
        case 's': linhaNova++;  break;
        case 'a': colunaNova--;  break;
        case 'd': colunaNova++;  break;
    }

    //Impede que o carro saia da tela
    if(linhaNova < 0 || linhaNova >= LINHA || colunaNova < 0 || colunaNova >= VISAO) {
        return;
    }

    // Movimento válido:
    carro.combustivel--; // só gasta combustível se o movimento for válido
    carro.linha = linhaNova;
    carro.coluna = colunaNova;

    verificaPosicao(carro, pista); // bateu? chegou? pegou F ou $?
}

void moveMatriz(Carro &carro, char pista[][COLUNA]) { // a pista anda 1 coluna pra esquerda; o carro fica parado na tela
    carro.deslocamento++;
    carro.combustivel--; // o carro esta andando, entao gasta combustivel
    verificaPosicao(carro, pista); // o que chegou ate o carro?
}

bool jogoAcabou(const Carro &carro) { // O jogo acabou? vai ser true se carro.chegou for true ou o combustivel <= 0 ou carro.bateu for true
    return carro.chegou || carro.bateu || carro.combustivel <= 0 ;
}


// ===================== Desenho na tela =====================

void imprimeInstrucoes() {
    cout << "========================================= CORRIDA NO TERMINAL =========================================" << endl;
    cout << endl;
    cout << "  OBJETIVO:  chegar ao E sem ficar sem combustivel e sem bater nos obstaculos" << endl;
    cout << "  CONTROLES: [W] cima   [A] esquerda   [S] baixo   [D] direita   (sem Enter)" << endl;
    cout << "  A pista vem na sua direcao: desvie dos obstaculos!" << endl;
    cout << "  LEGENDA:   'C' carro    '#' obstaculo    'F' combustivel    '$' moeda    'E' chegada" << endl;
    cout << endl;
    cout << "=======================================================================================================" << endl;
    cout << endl;
}

void imprimeCabecalho(Carro &carro) { // Literalmente so vai imprimir a gasolina e a pontuacao
    // Os espacos no final apagam o que sobrou da linha anterior (ex.: quando a gasolina cai de 10L pra 9L)
    cout << "Gasolina: " << carro.combustivel << "L" <<"   " << "Pontuacao: " << carro.pontos << " pontos" << "     " << endl;
}

void imprimeBorda() { // Imprime borda horizontal
    for(int i=0; i < 2 * VISAO + 3; i++) {
        cout << "-";
    }
    cout << endl;
}

void subirCursor() { // sobe o cursor ate o comeco da pista, pra desenhar a proxima tela por cima da anterior
    cout << "\033[" << ALTURA << "A"; // \033[11A = "suba 11 linhas"
}

void imprimePista(Carro &carro, char pista[][COLUNA]) { // desenha o cabecalho e a pista (as instrucoes sao impressas so uma vez, no main)
    imprimeCabecalho(carro);
    imprimeBorda();

    // Mostra so VISAO colunas da pista, comecando em carro.deslocamento.
    // Quando o deslocamento aumenta, a pista "anda" pra esquerda na tela.
    for(int i=0; i<LINHA; i++) {
        cout << "| ";
        for(int j=0; j<VISAO; j++) {
            if(i == carro.linha && j == carro.coluna) {
                cout << "C "; // o carro
            } else {
                cout << celula(pista, i, carro.deslocamento + j) << " ";
            }
        }
        cout << "|" << endl;
    }
    imprimeBorda();
}


// ===================== Programa principal =====================

int escolherDificuldade() {
    int nivel;

    cout << "Escolha a dificuldade:" << endl;
    cout << "1 - Fácil" << endl;
    cout << "2 - Médio" << endl;
    cout << "3 - Difícil" << endl;

    cin >> nivel;

    while(nivel < 1 || nivel > 3) {
        cin.clear(); // tava dando bug qnd digitava uma letra
        cin.ignore(10000, '\n');
        cout << "Opção inválida! Digite 1, 2 ou 3: ";
        cin >> nivel;
    }

    return nivel;
}

int main() {

    int nivel = escolherDificuldade();

    // Cada nivel tem uma pista e uma velocidade (tempo em ms entre cada passo da pista)
    char nomePista[50];
    int velocidade;

    if(nivel == 1) {
        strcpy(nomePista, "pista1.txt");
        velocidade = 500;
    } else if(nivel == 2) {
        strcpy(nomePista, "pista2.txt");
        velocidade = 380;
    } else {
        strcpy(nomePista, "pista3.txt");
        velocidade = 280;
    }

    char pista[LINHA][COLUNA];
    Carro carro;

    if (!lerConfig(carro)) {
        cout << "Erro ao ler config.txt" << endl;
        return 1;
    }

    if (!lerPista(pista, carro, nomePista)) {
        cout << "Erro ao abrir " << nomePista << endl;
        return 1;
    }

    preparaTerminal(); // a partir daqui as teclas sao lidas na hora, sem Enter

    // Tela de espera: mostra as instrucoes e a pista parada ate o jogador apertar W, A, S ou D
    cout << "\033[2J\033[H"; // limpa a tela e vai pro topo
    imprimeInstrucoes(); // impressa uma vez so: ela nao muda durante o jogo
    imprimePista(carro, pista);
    cout << ">>> Aperte W, A, S ou D para comecar <<<" << flush;
    while(lerTecla() == 0) {
        esperaMs(20);
    }
    cout << "\r                                         \r"; // apaga o aviso (escreve espacos por cima)

    // Loop do jogo: roda a cada 20 ms
    int tempo = 0; // quanto tempo passou desde o ultimo passo da pista

    while(!jogoAcabou(carro)) {

        // 1) Se o jogador apertou W, A, S ou D, move o carro
        char tecla = lerTecla();
        if(tecla != 0) {
            validaMovimentoCarro(carro, pista, tecla);
        }

        // 2) Quando der o tempo, a pista anda 1 coluna
        tempo = tempo + 20;
        if(tempo >= velocidade && !jogoAcabou(carro)) {
            moveMatriz(carro, pista);
            tempo = 0;
        }

        // 3) Desenha a tela por cima da anterior e espera 20 ms
        subirCursor();
        imprimePista(carro, pista);
        esperaMs(20);
    }

    restauraTerminal(); // terminal volta ao normal

    if(carro.chegou) {
        cout << "Parabens! Voce chegou ao final da pista!" << endl;
    } else if (carro.bateu) {
        cout << "Você bateu em um obstaculo! Fim de jogo!" << endl;
    } else {
        cout << "Você ficou sem combustivel! Fim de jogo!" << endl;
    }

    cout << "Pontuação final: " << carro.pontos << " ponto(s)" << endl;

    return 0;
}
