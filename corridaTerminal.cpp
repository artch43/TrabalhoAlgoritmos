#include <iostream>
#define  LINHAS 8
#define  COLUNAS 50
using namespace std;


struct Carro {
    // O carro deve conter combustivel, pontos, linha e a coluna que ele se encontra (posicao) 
    float combustivel; // a gente tem que definir um valor inicial pro combustivel
    long int pontos = 0; // ele começa com 0 pontos
    int linha;
    int coluna;
    bool chegou = false; // chegou fica false por padrao, pro jogo rodar 
    bool bateu = false; // fica true se o carro bater em algum obstáculo
};



char lerTecla() {

    char tecla = ' '; // A tecla começa com um espaço vazio pra não dar nenhum erro. Se ela não fosse inicializada, poderia pegar um lixo de memoria 'w' e pularia a leitura;

    while(tecla != 'w' && tecla != 'a' && tecla != 's' && tecla != 'd') { // While vai rodar enquanto o usuario nao inserir alguma das teclas
        cin >> tecla;

        if(tecla >= 'A' && tecla <= 'Z') {
            tecla = tecla + ('a' - 'A'); // Vai converter maiúscula pra minúscula
        }

        if(tecla != 'w' && tecla != 'a' && tecla != 's' && tecla != 'd') {
            cout << "Tecla inválida! Use 'W', 'A', 'S', 'D'" << endl; // Erro se inserir tecla inválida
        }
    } 

    return tecla; // Retorna a tecla pra função moverCarro
}


void validaMovimentoCarro (Carro &carro, char pista[][COLUNAS], char tecla) { //impede que o carro saia da pista + consome combustível e atualiza posição do carro se o movimento for válido.
    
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
        case 'd': colunaNova++;  break; //tirei o combustivel daqui e vou deixer ele dentro do movimento válido 
    }

    // Fora da pista, não vai conseguir andar:
    if(linhaNova < 0 || linhaNova >= LINHAS || colunaNova < 0) {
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
        carro.combustivel++;
    }

    if(pista[linhaNova][colunaNova] == '$') {
        carro.pontos++;
    }

    pista[linhaNova][colunaNova] = 'C'; // Agora, como a linhaNova e a colunaNova recebem a posicao do carro, a posicao atual dele vira 'C';
}

void imprimeCabecalho(Carro &carro) { // Literalmente so vai imprimir a gasolina e a pontuacao
    cout << "Gasolina: " << carro.combustivel << "L" <<"   " << "Pontuacao: " << carro.pontos << " pontos" <<endl;
}

void imprimeBorda() { // Literalmente so vai imprimir as bordas de cima

    for(int i=0; i<40; i++) {
        cout << "-";
    }

    cout << endl; 
}


void imprimePista(Carro &carro, char pista[][COLUNAS]) { // Literalmente so vai imprimir a pista, com o carro na posição correta

    imprimeCabecalho(carro);
    imprimeBorda();

    for(int i=0; i<8; i++) {
        cout << "| ";
        for(int j=0; j<10; j++) {
            cout << pista[i][j] << " ";            
        }
        cout << "                 |"; // Tem q alterar isso aq, pq a gente vai aumentar o numero de colunas
        cout<< endl;
        
    }
    imprimeBorda();
}


bool jogoAcabou(const Carro &carro) { // O jogo acabou? vai ser true se carro.chegou for true ou o combustivel <= 0 ou carro.bateu for true
    return carro.chegou || carro.bateu || carro.combustivel <= 0 ; 
}

int main() {
    
    // Joguei a matriz na main pra gnt poder usar ela de parametro em tudo
    char pista[LINHAS][COLUNAS] = {
    {' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', 'E'},
    {' ', ' ', '#', ' ', ' ', 'F', ' ', ' ', '$', 'E'},
    {' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', 'E'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', 'E'},
    {'C', ' ', '#', ' ', '$', ' ', '$', ' ', ' ', 'E'},
    {' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', 'E'},
    {' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '$', 'E'},
    {' ', ' ', ' ', ' ', 'F', ' ', '#', ' ', ' ', 'E'}
};

    Carro carro; // coloquei o carro na main pq se eu colocar ele dentro da função, ele vai ser destruido e recriado a cada vez que a função for chamada, ai essa porra nao vai andar nunca
    carro.combustivel = 30; // coloquei 30 só como exemplo, a gente pode mudar depois 
    carro.linha = 4;
    carro.coluna = 0;
    
    while(!jogoAcabou(carro)) { // Loop pro jogo rodar, enquanto o for diferente de jogoAcabou;
        imprimePista(carro, pista);
        char tecla = lerTecla();
        validaMovimentoCarro(carro, pista, tecla);
    }

    imprimePista(carro, pista); //pra mostrar como a pista fica no final do jogo

    if(carro.chegou) {
        cout << "Parabéns! Você chegou ao final da pista!" << endl;
    } else if (carro.bateu) {
        cout << "Você bateu em um obstáculo! Fim de jogo!" << endl;
    } else {
        cout << "Você ficou sem combustível! Fim de jogo!" << endl;
    }

}   