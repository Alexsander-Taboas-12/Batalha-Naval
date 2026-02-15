#include <stdio.h>

// Definição de constantes para facilitar a manutenção do código
#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define AGUA 0
#define NAVIO 3

int main() {
    // 1. Represente o Tabuleiro: Matriz 10x10
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    // Vetores que representam a estrutura dos navios (preenchidos com 3)
    int navioHorizontal[TAMANHO_NAVIO] = {NAVIO, NAVIO, NAVIO};
    int navioVertical[TAMANHO_NAVIO] = {NAVIO, NAVIO, NAVIO};

    // Variáveis de controle para os loops
    int i, j;

    // Inicialização do Tabuleiro: Preenchendo tudo com Água (0)
    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }

    // --- POSICIONAMENTO DOS NAVIOS ---
    
    // Coordenadas para o Navio Horizontal (Linha 2, Coluna 4)
    // Nota: Como o tamanho é 3, ele ocupará as colunas 4, 5 e 6.
    int linhaH = 2;
    int colunaH = 4;

    // Posicionando Navio Horizontal
    // Validação simples visual: Coluna 4 + tamanho 3 = 7 (menor que 10, ok)
    for (i = 0; i < TAMANHO_NAVIO; i++) {
        // Copia o valor do vetor 'navioHorizontal' para a matriz
        // Varia-se a COLUNA (colunaH + i) mantendo a linha fixa
        tabuleiro[linhaH][colunaH + i] = navioHorizontal[i];
    }

    // Coordenadas para o Navio Vertical (Linha 6, Coluna 8)
    // Nota: Como o tamanho é 3, ele ocupará as linhas 6, 7 e 8.
    int linhaV = 6;
    int colunaV = 8;

    // Posicionando Navio Vertical
    // Validação simples visual: Linha 6 + tamanho 3 = 9 (menor que 10, ok)
    // Validação de sobreposição: As coordenadas (6,8) estão longe de (2,4), ok.
    for (i = 0; i < TAMANHO_NAVIO; i++) {
        // Copia o valor do vetor 'navioVertical' para a matriz
        // Varia-se a LINHA (linhaV + i) mantendo a coluna fixa
        tabuleiro[linhaV + i][colunaV] = navioVertical[i];
    }

    // --- EXIBIÇÃO DO TABULEIRO ---

    printf("--- Batalha Naval: Tabuleiro Inicial ---\n\n");
    
    // Cabeçalho das colunas (opcional, para estética)
    printf("  ");
    for(j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf("%d ", j);
    }
    printf("\n");

    // Loop principal de exibição
    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        // Exibe o número da linha à esquerda
        printf("%d ", i);
        
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            // Imprime o valor da célula (0 ou 3) seguido de um espaço
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n"); // Quebra de linha ao fim de cada linha da matriz
    }

    return 0;
}