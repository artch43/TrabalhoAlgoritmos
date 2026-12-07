#include <iostream>
#include <fstream>
#include <cstring>

#define  LINHA 8
#define  COLUNA 50

using namespace std;


struct Carro {
    //criamos uma struct pro carro, para definir as propriedades dele durante o jogo
    int combustivel = 0; 
    int pontos = 0; 
    int linha = 4; 
    int coluna = 0;
    //foi definido que ele começasse no início da pista, ao centro
    int combustivel_recarga = 0;
    bool chegou = false; // chegou fica false por padrao, pro jogo rodar 
    bool bateu = false; // fica true se o carro bater em algum obstáculo
};

bool lerConfig(Carro &carro) { //função que lê o arquivo config.txt e define os paramêtros de combustível
    ifstream arq("config.txt");
    if (!arq.is_open()) { // método que verifica se o arquivo foi realmente aberto
        return false;
    }

    char lixo[100];
    char lixo2[100]; 
    arq >> lixo >> carro.combustivel; // lê do arquivo, guarda o texto no vetor de caractere e o número na variável que desejamos
    arq >> lixo2 >> carro.combustivel_recarga;

    if (arq.fail()) { // método que checa se a leitura foi feita corretamente (mesmo tipo da variável/conteúdo vazio)
        arq.close();
        return false;
    }

    arq.close();
    return true;
}

char lerTecla() {

    char tecla = ' '; // A tecla começa com um espaço vazio pra não dar nenhum erro. Se ela não fosse inicializada, poderia pegar um lixo de memoria 'w' e pularia a leitura;

    while(tecla != 'w' && tecla != 'a' && tecla != 's' && tecla != 'd') { // While vai rodar enquanto o usuario nao inserir alguma das teclas
        cin >> tecla;

        if(tecla >= 'A' && tecla <= 'Z') {
            tecla = tecla + ('a' - 'A'); // Vai converter maiúscula pra minúscula
        }

        if(tecla != 'w' && tecla != 'a' && tecla != 's' && tecla != 'd') {
            cout << "Tecla invalida! Use 'W', 'A', 'S', 'D'" << endl; // Erro se inserir tecla inválida
        }
    } 

    return tecla; // Retorna a tecla pra função moverCarro
}


void validaMovimentoCarro (Carro &carro, char pista[][COLUNA], char tecla) { //impede que o carro saia da pista + consome combustível e atualiza posição do carro se o movimento for válido.
    
    // Tem que guardar a posicao antiga do carro:
    int linhaAntiga = carro.linha;
    int colunaAntiga = carro.coluna;

   // Agora, a gente declara a posição NOVA dele, pro carro andar:
    int linhaNova = carro.linha;
    int colunaNova = carro.coluna; 

    
    switch(tecla) {
        case 'w': linhaNova--;  break;
        case 's': linhaNova++;  break;
        case 'a': colunaNova--;  break;
        case 'd': colunaNova++;  break;
    }

    //Impede que o carro ultrapasse as fronteiras da pista
    if(linhaNova < 0 || linhaNova >= LINHA || colunaNova < 0 || colunaNova >= COLUNA) {
        return; 
    }

    // Se bater o jogo acaba
    if(pista[linhaNova][colunaNova] == '#') {
        carro.bateu = true; // Se o carro bater, bateu vai ser true e o jogo vai acabar
        return;
    }

    // Movimento válido:
    carro.combustivel--; //Passei o combustivel pra cá, pq só vai gastar combustível se o movimento for válido
    pista[linhaAntiga][colunaAntiga] = ' '; // A posicao antiga dele vira um espaço em branco;
    carro.linha = linhaNova; 
    carro.coluna = colunaNova;

    if(pista[linhaNova][colunaNova] == 'E') {
        carro.chegou = true; // Jogo vai acabar
 }

    if(pista[linhaNova][colunaNova] == 'F') {
        carro.combustivel += carro.combustivel_recarga;
    }

    if(pista[linhaNova][colunaNova] == '$') {
        carro.pontos++;
    }       

    pista[linhaNova][colunaNova] = 'C'; // Agora, como a linhaNova e a colunaNova recebem a posicao do carro, a posicao atual dele vira 'C';
}

void imprimeCabecalho(Carro &carro) { // Literalmente so vai imprimir a gasolina e a pontuacao
    cout << "Gasolina: " << carro.combustivel << "L" <<"   " << "Pontuacao: " << carro.pontos << " pontos" <<endl;
}


void imprimeBorda() { // Imprime borda horizontal

    for(int i=0; i < 2 * COLUNA + 3; i++) {
        cout << "-";
    }

    cout << endl; 
}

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


void imprimeInstrucoes() {
    cout << "========================================= CORRIDA NO TERMINAL =========================================" << endl;
    cout << endl;
    cout << "  OBJETIVO:  chegar ao E sem ficar sem combustivel e sem bater nos obstaculos" << endl;
    cout << "  CONTROLES: [W] cima   [A] esquerda   [S] baixo   [D] direita   (digite e aperte Enter)" << endl;
    cout << "  LEGENDA:   'C' carro    '#' obstaculo    'F' combustivel    '$' moeda    'E' chegada" << endl;
    cout << endl;
    cout << "=======================================================================================================" << endl;
    cout << endl;
}

void imprimePista(Carro &carro, char pista[LINHA][COLUNA]) { // Literalmente so vai imprimir a pista, com o carro na posição correta
    cout << "\033[2J\033[3J\033[H" << flush; //Deixa o terminal estático, mostrando a pista atual
    imprimeInstrucoes();
    imprimeCabecalho(carro);
    imprimeBorda();

    for(int i=0; i<LINHA; i++) {
        cout << "| ";
        for(int j=0; j<COLUNA; j++) {
            cout << pista[i][j] << " ";            
        }
        cout << "|"; 
        cout<< endl;
        
    }
    imprimeBorda();
}

bool lerPista(char pista[][COLUNA], Carro &carro, const char nomeArquivo[]){
    ifstream arq(nomeArquivo);
    if (!arq.is_open()) {
        return false;
    }
        for (int i = 0; i < LINHA; i++) {
            for (int j = 0; j < COLUNA; j++) {
                arq.get(pista[i][j]);
                if (pista[i][j] == 'C') {
                    carro.linha = i;
                    carro.coluna = j;
                }
            }
            arq.ignore(10000, '\n'); 
        }   
        
    arq.close();
    return true;
}

bool jogoAcabou(const Carro &carro) { // O jogo acabou? vai ser true se carro.chegou for true ou o combustivel <= 0 ou carro.bateu for true
    return carro.chegou || carro.bateu || carro.combustivel <= 0 ; 
}

int main() {
    
    int nivel = escolherDificuldade();

    char nomePista[20];

    if(nivel == 1) strcpy(nomePista,"pista1.txt");
    else if(nivel == 2) strcpy(nomePista, "pista2.txt");
    else strcpy(nomePista, "pista3.txt");

    char pista[LINHA][COLUNA];
    
    Carro carro;

    ifstream arq(nomePista);
    if(!arq) {
        cout << "Erro ao abrir " << nomePista << endl;
        return 1;
    }

    if (!lerConfig(carro)) {
        cout << "Erro ao ler config.txt" << endl;
        return 1;
    }

    if (!lerPista(pista, carro, nomePista)) {
        cout << "Erro ao abrir " << nomePista << endl;
        return 1;
    }

    while(!jogoAcabou(carro)) { // Loop pro jogo rodar, enquanto o for diferente de jogoAcabou;
        imprimePista(carro, pista);
        char tecla = lerTecla();
        validaMovimentoCarro(carro, pista, tecla);
    }

    imprimePista(carro, pista); //pra mostrar como a pista fica no final do jogo

    if(carro.chegou) {
        cout << "Parabens! Voce chegou ao final da pista!" << endl;
    } else if (carro.bateu) {
        cout << "Você bateu em um obstaculo! Fim de jogo!" << endl;
    } else {
        cout << "Você ficou sem combustivel! Fim de jogo!" << endl;
    }

    cout << "Pontuação final: " << carro.pontos << " ponto(s)" << endl;

}   