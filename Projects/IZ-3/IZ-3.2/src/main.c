#include "app.h"

int main() {
    int B[10][10];

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if ((i + j) % 2 == 0) {
                B[i][j] = 1;
            }
            else {
                B[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", B[i][j]);
        }
        printf("\n");
    }

    return 0;
}