#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>
#include <windows.h>

#define LARGURA 50  // Largura do tabuleiro
#define ALTURA 20   // Altura do tabuleiro

// Estrutura para os nós da cobra
typedef struct No {
    int x, y;           // Posição (x, y) do nó no tabuleiro
    struct No *proximo; // Ponteiro para o próximo nó
} No;

// Variáveis globais
No *cabeca = NULL, *cauda = NULL; // Ponteiros para a cabeça e cauda da cobra
int comidaX, comidaY;             // Posição da comida
int pontuacao = 0;                // Pontuação do jogador
char direcao = 'd';               // Direção inicial da cobra (d = direita)

// Protótipos das funções
void adicionarNo(int x, int y);
void inicializarCobra();
void gerarComida();
void desenharTabuleiro();
void desenharCobra();
void desenharComida();
void desenharJogo(); // Função para centralizar os desenhos
void moverCobra();

// Função principal
int main() {
    inicializarCobra(); // Inicializa a cobra
    gerarComida();      // Gera a primeira comida

    while (1) {
        desenharJogo(); // Desenha o jogo (tabuleiro, comida, cobra e pontuação)

        // Verifica se uma tecla foi pressionada
        if (_kbhit()) {
            char tecla = _getch();
            // Evitar reversão de direção (exemplo: não permitir ir para a esquerda quando está indo para a direita)
            if ((tecla == 'w' && direcao != 's') ||
                (tecla == 's' && direcao != 'w') ||
                (tecla == 'a' && direcao != 'd') ||
                (tecla == 'd' && direcao != 'a')) {
                direcao = tecla; // Atualiza a direção da cobra
            }
        }

        moverCobra(); // Move a cobra
        Sleep(100);  // Pausa para controlar a velocidade do jogo
    }

    return 0;
}

// Implementação das funções

// Adiciona um novo nó à cobra
void adicionarNo(int x, int y) {
    No *novoNo = (No *)malloc(sizeof(No));
    novoNo->x = x;
    novoNo->y = y;
    novoNo->proximo = NULL;

    if (cabeca == NULL) {
        cabeca = cauda = novoNo; // Se a cobra estiver vazia, o novo nó é a cabeça e a cauda
    } else {
        novoNo->proximo = cabeca; // O novo nó aponta para a cabeça atual
        cabeca = novoNo;          // O novo nó se torna a nova cabeça
    }
}

// Inicializa a cobra com um nó no centro do tabuleiro
void inicializarCobra() {
    adicionarNo(LARGURA / 2, ALTURA / 2);
}

// Gera a comida em uma posição aleatória do tabuleiro
void gerarComida() {
    srand(time(NULL)); // Inicializa a semente do gerador de números aleatórios
    comidaX = rand() % (LARGURA - 2) + 1;  // Gera uma posição X aleatória
    comidaY = rand() % (ALTURA - 2) + 1;   // Gera uma posição Y aleatória
}

// Desenha o tabuleiro (bordas)
void desenharTabuleiro() {
    system("cls"); // Limpa a tela
    for (int i = 0; i < ALTURA; i++) {
        for (int j = 0; j < LARGURA; j++) {
            if (i == 0 || i == ALTURA - 1 || j == 0 || j == LARGURA - 1) {
                printf("#"); // Desenha as bordas do tabuleiro
            } else {
                printf(" "); // Espaço vazio dentro do tabuleiro
            }
        }
        printf("\n");
    }
}

// Desenha a comida no tabuleiro
void desenharComida() {
    // Posiciona o cursor na posição da comida e desenha
    COORD coord;
    coord.X = comidaX;
    coord.Y = comidaY;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    printf("*");
}

// Desenha a cobra no tabuleiro
void desenharCobra() {
    No *temp = cabeca;
    int ehCabeca = 1; // Flag para identificar a cabeça da cobra

    while (temp != NULL) {
        // Posiciona o cursor na posição do nó e desenha
        COORD coord;
        coord.X = temp->x;
        coord.Y = temp->y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

        if (ehCabeca) {
            printf("O"); // Cabeça da cobra
            ehCabeca = 0; // Após a cabeça, o restante é corpo
        } else {
            printf("o"); // Corpo da cobra
        }

        temp = temp->proximo;
    }
}

// Função para centralizar os desenhos e exibir a pontuação
void desenharJogo() {
    desenharTabuleiro();  // Desenha o tabuleiro
    desenharComida();     // Desenha a comida
    desenharCobra();      // Desenha a cobra

    // Exibe a pontuação
    COORD coord;
    coord.X = 0;
    coord.Y = ALTURA;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    printf("Pontuacao: %d\n", pontuacao);
}

// Move a cobra com base na direção atual
void moverCobra() {
    int novoX = cabeca->x, novoY = cabeca->y;

    // Atualiza a posição da cabeça com base na direção
    switch (direcao) {
        case 'w': novoY--; break; // Cima
        case 's': novoY++; break; // Baixo
        case 'a': novoX--; break; // Esquerda
        case 'd': novoX++; break; // Direita
    }

    // Verifica colisão com as bordas
    if (novoX == 0 || novoX == LARGURA - 1 || novoY == 0 || novoY == ALTURA - 1) {
        printf("Fim de jogo!\n");
        exit(0);
    }

    // Verifica colisão com o próprio corpo
    No *temp = cabeca;
    while (temp != NULL) {
        if (temp->x == novoX && temp->y == novoY) {
            printf("Fim de jogo!\n");
            exit(0);
        }
        temp = temp->proximo;
    }

    // Adiciona uma nova cabeça na posição atualizada
    adicionarNo(novoX, novoY);

    // Verifica se a cobra comeu a comida
    if (novoX == comidaX && novoY == comidaY) {
        pontuacao++; // Aumenta a pontuação
        gerarComida(); // Gera uma nova comida
    } else {
        // Remove a cauda se a cobra não comeu a comida
        if (cabeca != cauda) {
            No *temp = cabeca;
            while (temp->proximo != cauda) {
                temp = temp->proximo;
            }
            free(cauda); // Libera a memória da cauda
            cauda = temp; // Atualiza a cauda
            cauda->proximo = NULL;
        }
    }
}
