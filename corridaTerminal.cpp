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
};


void validaMovimentoCarro (Carro &carro,char tecla) { //impede que o carro saia da pista + consome combustível e atualiza posição do carro se o movimento for válido.
    
    switch (tecla){
        case 'D':
            if (carro.coluna == COLUNAS - 1) //limite da pista
                return;
            else {
                carro.coluna ++;
                carro.combustivel --;
            }
            break;
        case 'A':
            if (carro.coluna == 0) //esse caso só vai ocorrer no início do jogo, porque a linha de chegada vai sumir do terminal conforme o jogo vai rolando;
                return;
            else { //coloquei chaves aqui pq nao ia pegar o combustivel do carro 
                carro.coluna --;
                carro.combustivel --;
            }
                break;
        case 'W':
            if (carro.linha == 0/*limite da pista*/)
                return;
            else {
                carro.linha --;
                carro.combustivel --;
            }
                break;
        case 'S':
            if (carro.linha == 7/*limite da pista*/) 
                return;
            else {
                carro.linha ++;
                carro.combustivel --;
            }
            break;
    }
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


void imprimePista(Carro &carro) { // Literalmente so vai imprimir a pista, com o carro na posição correta
    
    char pista[LINHAS][COLUNAS] = {
    {' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' '},
    {' ', ' ', '#', ' ', ' ', 'F', ' ', ' ', '$', ' '},
    {' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', 'E'},
    {'C', ' ', '#', ' ', '$', ' ', '$', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '$', ' '},
    {' ', ' ', ' ', ' ', 'F', ' ', '#', ' ', ' ', 'E'}
};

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


bool moverCarro(char tecla) {
//fiz uma parecida já
//pode arrancar isso aq fora ent
}






int main() {
    Carro carro; // coloquei o carro na main pq se eu colocar ele dentro da função, ele vai ser destruido e recriado a cada vez que a função for chamada, ai essa porra nao vai andar nunca
    carro.combustivel = 30; // coloquei 30 só como exemplo, a gente pode mudar depois 
    carro.linha = 4;
    carro.coluna = 0;

    imprimePista(carro);

    char tecla = lerTecla();
    cout << tecla;
    validaMovimentoCarro(carro, tecla);



}    