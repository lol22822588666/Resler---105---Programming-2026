#include "app.h"

int main() {
	int N = 100;
	int A[100];

    for (int i = 0; i < N; i++) {
        A[i] = rand() % 10;
        printf("%d ", A[i]);
    }

    int max_zeros = 0;
    int current_zeros = 0;

    for (int i = 0; i < N; i++) {
        if (A[i] == 0) {
            current_zeros++;
            if (current_zeros > max_zeros) {
                max_zeros = current_zeros;
            }
        }
        else {
            current_zeros = 0;
        }
    }

    printf("\nMax zeros: %d\n", max_zeros);

    return 0;
}