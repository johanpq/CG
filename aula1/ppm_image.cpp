#include <stdio.h>

int main() {
    int largura = 64;
    int altura = 64;
    int b = 100;
    printf("P3\n");
    printf("%d %d\n", altura, largura);
    printf("255\n");
    for(int r = 0; r < largura; r++) {
        for(int g = 0; g < altura; g++) {
            printf("%d\t%d\t%d\t", r, g, b);
        }
    }
}