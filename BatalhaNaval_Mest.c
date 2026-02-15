#include <stdio.h>
#include <stdlib.h>

#define TAM_TAB 10
#define TAM_HAB 5 // Tamanho das matrizes de habilidade (5x5)
#define AGUA 0
#define NAVIO 3
#define HABILIDADE 5

// Função para exibir o tabuleiro formatado
void exibirTabuleiro(int tabuleiro[TAM_TAB][TAM_TAB]) {
    printf("\n    ");
    for(int j = 0; j < TAM_TAB; j++) printf("%d ", j);
    printf("\n");

    for (int i = 0; i < TAM_TAB; i++) {
        printf("%d | ", i);
        for (int j = 0; j < TAM_TAB; j++) {
            if (tabuleiro[i][j] == AGUA) printf(". ");
            else if (tabuleiro[i][j] == NAVIO) printf("N ");
            else if (tabuleiro[i][j] == HABILIDADE) printf("X ");
        }
        printf("\n");
    }
}

int main() {
    int tabuleiro[TAM_TAB][TAM_TAB] = {0};

    // --- POSICIONAMENTO DE NAVIOS (Nível Anterior) ---
    // Horizontal
    for(int j=1; j<4; j++) tabuleiro[1][j] = NAVIO;
    // Vertical
    for(int i=2; i<5; i++) tabuleiro[i][6] = NAVIO;
    // Diagonais
    for(int i=0; i<3; i++) tabuleiro[5+i][1+i] = NAVIO;
    for(int i=0; i<3; i++) tabuleiro[8-i][6+i] = NAVIO;

    // --- CRIAÇÃO DAS MATRIZES DE HABILIDADE (5x5) ---
    int habilidadeCone[TAM_HAB][TAM_HAB] = {0};
    int habilidadeCruz[TAM_HAB][TAM_HAB] = {0};
    int habilidadeOctaedro[TAM_HAB][TAM_HAB] = {0};

    // Construção Dinâmica: Cone (Triângulo para baixo)
    for (int i = 0; i < 3; i++) { // Apenas as primeiras 3 linhas para formar o cone
        for (int j = 0; j < TAM_HAB; j++) {
            if (j >= (2 - i) && j <= (2 + i)) {
                habilidadeCone[i][j] = 1;
            }
        }
    }

    // Construção Dinâmica: Cruz
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (i == 2 || j == 2) { // Centro da matriz 5x5 é o índice 2
                habilidadeCruz[i][j] = 1;
            }
        }
    }

    // Construção Dinâmica: Octaedro (Losango)
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            // Lógica de distância de Manhattan: soma das distâncias absolutas do centro
            if (abs(i - 2) + abs(j - 2) <= 2) {
                habilidadeOctaedro[i][j] = 1;
            }
        }
    }

    // --- SOBREPOSIÇÃO NO TABULEIRO ---
    // Definimos pontos de origem (centro da matriz 5x5 no tabuleiro)
    int origens[3][2] = {
        {1, 1}, // Origem Cone (Topo esquerdo)
        {4, 4}, // Origem Cruz (Centro)
        {7, 1}  // Origem Octaedro (Base esquerda)
    };

    // Aplicando as habilidades usando ponteiros/referência para as matrizes criadas
    // Aqui exemplificamos a aplicação do Octaedro e Cruz no tabuleiro principal
    for (int h = 0; h < 3; h++) {
        int origL = origens[h][0];
        int origC = origens[h][1];

        for (int i = 0; i < TAM_HAB; i++) {
            for (int j = 0; j < TAM_HAB; j++) {
                // Cálculo da posição no tabuleiro real
                int tabL = origL + i - 2; 
                int tabC = origC + j - 2;

                // Validação de limites (Garante que não saia da matriz 10x10)
                if (tabL >= 0 && tabL < TAM_TAB && tabC >= 0 && tabC < TAM_TAB) {
                    // Seleciona qual habilidade aplicar baseado no loop 'h'
                    int valorHabilidade = 0;
                    if (h == 0) valorHabilidade = habilidadeCone[i][j];
                    if (h == 1) valorHabilidade = habilidadeCruz[i][j];
                    if (h == 2) valorHabilidade = habilidadeOctaedro[i][j];

                    if (valorHabilidade == 1) {
                        tabuleiro[tabL][tabC] = HABILIDADE;
                    }
                }
            }
        }
    }

    printf("### BATALHA NAVAL - MODO MESTRE ###\n");
    printf("Legenda: . (Agua) | N (Navio) | X (Habilidade)\n");
    exibirTabuleiro(tabuleiro);

    return 0;
}