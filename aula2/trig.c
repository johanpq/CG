#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define height 600
#define width 800
#define MAX_COLOR 255
#define Math_PI 3.14159265358979323846

typedef struct Ponto
{
    int x;
    int y;
} ponto;

typedef struct Pixel
{
    unsigned r;
    unsigned g;
    unsigned b;
} pixel, cor;

pixel imagem[height][width];   

cor azulClaro = {173, 216, 230};
cor vermelho = {255, 0, 0};

void limparTela(cor cores);
void salvarImagem(char *filename);
void criarPixel(int, int, cor);
void criarQuadrado(ponto, ponto, cor);
void criarLinha(ponto, ponto, cor);
void criarTriangulo(ponto, ponto, ponto, cor);
float converterGraus(float);

int main() {
    limparTela(azulClaro);
    float alpha = converterGraus(30);
    ponto p1 = {150, 100};
    ponto p2 = {650, 500};
    ponto PA = p1;
    ponto PB = {p2.x, 500*tangent(alpha) + 100};
    ponto PC = {150 + (500/tangent(alpha)), p2.y};
    //criarPixel(150, 100, vermelho);
    //criarPixel(650, 100, vermelho);
    //criarLinha((ponto){150, 100}, (ponto){650, 500}, vermelho);
    //criarQuadrado((ponto){200, 150}, (ponto){600, 450}, vermelho);
    criarRetangulo((ponto)p1, (ponto)p2, vermelho);
    criarTriangulo((ponto)p1, (ponto)p2, (ponto){650, 500}, vermelho);
    salvarImagem("imagem.ppm");

    return 0;
};


void limparTela(cor cores){
    for (unsigned i = 0; i < height; i++){
        for (unsigned j = 0; j < width; j++){
            criarPixel(j, i, cores);
        }
    }
};

void salvarImagem(char *filename) {
    FILE *fp = fopen(filename, "w");
    fprintf(fp, "P3\n");
    fprintf(fp, "%d %d\n", width, height);
    fprintf(fp, "%d\n", MAX_COLOR);

    for (unsigned i = 0; i < height; i++) {
        for (unsigned j = 0; j < width; j++) {
            fprintf(fp, "%d %d %d ", 
                imagem[i][j].r, 
                imagem[i][j].g, 
                imagem[i][j].b);
        }
        fprintf(fp, "\n");
    }
};

void criarLinha(ponto p1, ponto p2, cor cores){
    int dx = p2.x - p1.x;
    int dy = p2.y - p1.y;
    int passos = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    float incX = dx / (float) passos;
    float incY = dy / (float) passos;
    float x = p1.x;
    float y = p1.y;
    for (int i = 0; i <= passos; i++) {
        criarPixel((int)x+0.5, (int)y+0.5, cores);
        x += incX;
        y += incY;
    }
};

void criarQuadrado(ponto p1, ponto p2, cor cores ) {
    criarLinha((ponto){p1.x, p1.y}, (ponto){p2.x, p1.y}, cores);
    criarLinha((ponto){p2.x, p1.y}, (ponto){p2.x, p2.y}, cores);
    criarLinha((ponto){p2.x, p2.y}, (ponto){p1.x, p2.y}, cores);
    criarLinha((ponto){p1.x, p2.y}, (ponto){p1.x, p1.y}, cores);
};

float converterGraus(float graus) {
    return (Math_PI / graus) * (graus);
};

void criarTriangulo(ponto p1, ponto p2, ponto p3, cor cores) {
    criarLinha(p1, p2, cores);
    criarLinha(p2, p3, cores);
    criarLinha(p3, p1, cores);
};

void criarPixel(int x, int y, cor cores){
    if (x >= 0 && x < width && y >= 0 && y < height){
        imagem[y][x] = cores;
    }
};