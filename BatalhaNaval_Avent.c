#include <stdio.h>

// Definição de constantes
#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define AGUA 0
#define NAVIO 3

int main() {
    // 1. Represente o Tabuleiro: Matriz 10x10
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    // Vetor que representa a estrutura de um navio (corpo do navio)
    int navio[TAMANHO_NAVIO] = {NAVIO, NAVIO, NAVIO};

    // Variáveis de controle
    int i, j;

    // Inicialização do Tabuleiro (Preenchendo com Água)
    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }

    // --- POSICIONAMENTO DOS NAVIOS (4 UNIDADES) ---
    // Estratégia: Definir coordenadas fixas que visualmente não se sobreponham.

    // NAVIO 1: Horizontal
    // Posição: Linha 1, começando na Coluna 1
    // Ocupa: (1,1), (1,2), (1,3)
    int lin1 = 1, col1 = 1;
    for (i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[lin1][col1 + i] = navio[i];
    }

    // NAVIO 2: Vertical
    // Posição: Começando na Linha 2, Coluna 6
    // Ocupa: (2,6), (3,6), (4,6)
    int lin2 = 2, col2 = 6;
    for (i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[lin2 + i][col2] = navio[i];
    }

    // NAVIO 3: Diagonal Principal (Descendo para direita)
    // Lógica: Linha aumenta (+) e Coluna aumenta (+)
    // Posição: Começando na Linha 5, Coluna 1
    // Ocupa: (5,1), (6,2), (7,3)
    int lin3 = 5, col3 = 1;
    for (i = 0; i < TAMANHO_NAVIO; i++) {
        // Validação básica visual: 5+3=8 (ok), 1+3=4 (ok)
        tabuleiro[lin3 + i][col3 + i] = navio[i];
    }

    // NAVIO 4: Diagonal Secundária (Subindo para direita)
    // Lógica: Linha diminui (-) e Coluna aumenta (+)
    // Posição: Começando na Linha 8, Coluna 6
    // Ocupa: (8,6), (7,7), (6,8)
    int lin4 = 8, col4 = 6;
    for (i = 0; i < TAMANHO_NAVIO; i++) {
        // Validação básica visual: Linha vai de 8 a 6 (ok), Coluna de 6 a 8 (ok)
        tabuleiro[lin4 - i][col4 + i] = navio[i];
    }

    // --- EXIBIÇÃO DO TABULEIRO ---

    printf("--- Batalha Naval: Nivel Aventureiro ---\n");
    printf("Legenda: 0 = Agua, 3 = Navio\n\n");

    // Cabeçalho de colunas
    printf("   ");
    for(j = 0; j < TAMANHO_TABULEIRO; j++) printf("%d ", j);
    printf("\n");

    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%d  ", i); // Índice da linha
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    return 0;
}