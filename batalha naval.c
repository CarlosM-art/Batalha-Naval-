#include <stdio.h>
#include <stdlib.h>

#define N 10

// Utilitário: verifica se (r,c) está dentro do tabuleiro
int dentro(int r, int c) {
    return (r >= 0 && r < N && c >= 0 && c < N);
}

// Inicializa tabuleiro com água
void init_tab(char tab[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            tab[i][j] = '.';
        }
    }
}

// Coloca alguns navios só pra exemplo
void coloca_navios_demo(char tab[N][N]) {
    // navio horizontal (S)
    tab[2][2] = 'S';
    tab[2][3] = 'S';
    tab[2][4] = 'S';

    // navio vertical (S)
    tab[6][7] = 'S';
    tab[7][7] = 'S';
    tab[8][7] = 'S';
}

// Mostra tabuleiro com coordenadas
void print_tab(char tab[N][N]) {
    printf("    ");
    for (int c = 0; c < N; c++) printf("%2d ", c);
    printf("\n");

    for (int r = 0; r < N; r++) {
        printf("%2d |", r);
        for (int c = 0; c < N; c++) {
            printf(" %c ", tab[r][c]);
        }
        printf("|\n");
    }
}

// Marca impacto: se for água '.', vira '*'. Se for navio 'S', vira 'X' (acertou).
void marca(char tab[N][N], int r, int c) {
    if (!dentro(r, c)) return;

    if (tab[r][c] == '.') tab[r][c] = '*';
    else if (tab[r][c] == 'S') tab[r][c] = 'X';
    // se já for '*' ou 'X', mantém
}

/*
Habilidade 1: CRUZ (+)
Centro (r0,c0), alcance k:
atinge centro + k casas pra cima/baixo/esq/dir
*/
void habilidade_cruz(char tab[N][N], int r0, int c0, int k) {
    marca(tab, r0, c0);
    for (int d = 1; d <= k; d++) {
        marca(tab, r0 - d, c0);
        marca(tab, r0 + d, c0);
        marca(tab, r0, c0 - d);
        marca(tab, r0, c0 + d);
    }
}

/*
Habilidade 2: OCTAEDRO (diamante)
Centro (r0,c0), raio k:
atinge todas as casas com distância Manhattan <= k:
|r-r0| + |c-c0| <= k

Aqui entra bem o "condicional dentro do loop aninhado".
*/
void habilidade_octaedro(char tab[N][N], int r0, int c0, int k) {
    for (int r = r0 - k; r <= r0 + k; r++) {
        for (int c = c0 - k; c <= c0 + k; c++) {
            if (dentro(r, c)) {
                int dist = abs(r - r0) + abs(c - c0);
                if (dist <= k) {
                    marca(tab, r, c);
                }
            }
        }
    }
}

/*
Habilidade 3: CONE (triângulo em uma direção)
Centro (r0,c0), alcance k, direção:
'U' (up), 'D' (down), 'L' (left), 'R' (right)

Exemplo 'U':
linha r0-1 tem largura 1, r0-2 largura 3, etc.
Ou seja, para cada passo t = 1..k:
linha = r0 - t, colunas = c0-(t-1) .. c0+(t-1)
*/
void habilidade_cone(char tab[N][N], int r0, int c0, int k, char dir) {
    marca(tab, r0, c0); // opcional: centro também

    for (int t = 1; t <= k; t++) {
        if (dir == 'U') {
            int r = r0 - t;
            for (int c = c0 - (t - 1); c <= c0 + (t - 1); c++) {
                marca(tab, r, c);
            }
        } else if (dir == 'D') {
            int r = r0 + t;
            for (int c = c0 - (t - 1); c <= c0 + (t - 1); c++) {
                marca(tab, r, c);
            }
        } else if (dir == 'L') {
            int c = c0 - t;
            for (int r = r0 - (t - 1); r <= r0 + (t - 1); r++) {
                marca(tab, r, c);
            }
        } else if (dir == 'R') {
            int c = c0 + t;
            for (int r = r0 - (t - 1); r <= r0 + (t - 1); r++) {
                marca(tab, r, c);
            }
        }
    }
}

int main(void) {
    char tab[N][N];
    init_tab(tab);
    coloca_navios_demo(tab);

    printf("TABULEIRO INICIAL:\n");
    print_tab(tab);

    // Exemplo: aplicar cruz no (2,3) com alcance 3
    habilidade_cruz(tab, 2, 3, 3);

    // Exemplo: aplicar cone pra baixo a partir do (4,4) alcance 3
    habilidade_cone(tab, 4, 4, 3, 'D');

    // Exemplo: aplicar octaedro no (7,7) raio 2
    habilidade_octaedro(tab, 7, 7, 2);

    printf("\nTABULEIRO APOS HABILIDADES:\n");
    print_tab(tab);

    return 0;
}