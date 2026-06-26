#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int linhas;
    int colunas;
    int **pixels;
} Imagem;

Imagem alocar_imagem(int linhas, int colunas);
void preencher_aleatorio(Imagem *img);
void exibir_imagem(const Imagem *img, const char *nome);
Imagem fundir_imagens(const Imagem *img1, const Imagem *img2, int operacao);
void calcular_e_exibir_estatisticas(const Imagem *img);
void liberar_imagem(Imagem *img);
int clamp(int valor);

int main(int argc, char *argv[]) {
    if(argc < 3) {
        puts("Erro.");
        return 1;
    }
    int linhas = atoi(argv[1]);
    int colunas = atoi(argv[2]);
    int operacao;

    srand(time(NULL));

    printf("Número de Linhas : %d.\n", linhas);
    printf("Número de Colunas: %d.\n", colunas);

    if (linhas <= 0 || colunas <= 0) {
        printf("Dimensões inválidas.\n");
        return 1;
    }

    Imagem img1 = alocar_imagem(linhas, colunas);
    Imagem img2 = alocar_imagem(linhas, colunas);

    preencher_aleatorio(&img1);
    preencher_aleatorio(&img2);

    printf("\n--- IMAGENS ORIGINAIS ---\n");
    exibir_imagem(&img1, "Imagem 1");
    exibir_imagem(&img2, "Imagem 2");

    printf("--- OPERAÇÕES DE FUSÃO ---\n");
    printf("1 - Média dos pixels.\n");
    printf("2 - Maior valor entre pixels.\n");
    printf("3 - Menor valor entre pixels.\n");
    printf("4 - Diferença absoluta entre os pixels.\n");
    printf("Escolha a operação desejada: ");
    scanf("%d", &operacao);

    if (operacao < 1 || operacao > 4) {
        printf("Operação inválida.\n");
        liberar_imagem(&img1);
        liberar_imagem(&img2);
        return 1;
    }

    Imagem img_resultante = fundir_imagens(&img1, &img2, operacao);

    printf("\n--- IMAGEM RESULTANTE ---\n");
    exibir_imagem(&img_resultante, "Resultado da Fusão");

    calcular_e_exibir_estatisticas(&img_resultante);

    liberar_imagem(&img1);
    liberar_imagem(&img2);
    liberar_imagem(&img_resultante);

    printf("\nMemória liberada com sucesso. Programa encerrado.\n");
    return 0;
}

Imagem alocar_imagem(int linhas, int colunas) {
    Imagem img;
    img.linhas = linhas;
    img.colunas = colunas;

    img.pixels = (int **)malloc(linhas * sizeof(int *));
    if (img.pixels == NULL) {
        printf("Erro de alocação de memória!\n");
        exit(1);
    }

    for (int i = 0; i < linhas; i++) {
        img.pixels[i] = (int *)malloc(colunas * sizeof(int));
        if (img.pixels[i] == NULL) {
            printf("Erro de alocação de memória!\n");
            exit(1);
        }
    }

    return img;
}

void preencher_aleatorio(Imagem *img) {
    for (int i = 0; i < img->linhas; i++) {
        for (int j = 0; j < img->colunas; j++) {
            img->pixels[i][j] = rand() % 256;
        }
    }
}

void exibir_imagem(const Imagem *img, const char *nome) {
    printf("%s (%dx%d):\n", nome, img->linhas, img->colunas);
    for (int i = 0; i < img->linhas; i++) {
        for (int j = 0; j < img->colunas; j++) {
            printf("%3d ", img->pixels[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int clamp(int valor) {
    if (valor < 0) return 0;
    if (valor > 255) return 255;
    return valor;
}

Imagem fundir_imagens(const Imagem *img1, const Imagem *img2, int operacao) {
    Imagem res = alocar_imagem(img1->linhas, img1->colunas);

    for (int i = 0; i < res.linhas; i++) {
        for (int j = 0; j < res.colunas; j++) {
            int p1 = img1->pixels[i][j];
            int p2 = img2->pixels[i][j];
            int calculo = 0;

            switch (operacao) {
                case 1:
                    calculo = (p1 + p2) / 2;
                    break;
                case 2:
                    calculo = (p1 > p2) ? p1 : p2;
                    break;
                case 3:
                    calculo = (p1 < p2) ? p1 : p2;
                    break;
                case 4:
                    calculo = abs(p1 - p2);
                    break;
            }
            res.pixels[i][j] = clamp(calculo);
        }
    }
    return res;
}

void calcular_e_exibir_estatisticas(const Imagem *img) {
    int min = img->pixels[0][0];
    int max = img->pixels[0][0];
    long soma = 0;
    int total_pixels = img->linhas * img->colunas;

    for (int i = 0; i < img->linhas; i++) {
        for (int j = 0; j < img->colunas; j++) {
            int atual = img->pixels[i][j];
            if (atual < min) min = atual;
            if (atual > max) max = atual;
            soma += atual;
        }
    }

    float media = (float)soma / total_pixels;

    printf("--- ESTATÍSTICAS DA IMAGEM RESULTANTE ---\n");
    printf("Menor valor de pixel: %d\n", min);
    printf("Maior valor de pixel: %d\n", max);
    printf("Média dos valores:    %.2f\n\n", media);
}

void liberar_imagem(Imagem *img) {
    if (img->pixels != NULL) {
        for (int i = 0; i < img->linhas; i++) {
            free(img->pixels[i]);
        }
        free(img->pixels);
        img->pixels = NULL;
    }
}