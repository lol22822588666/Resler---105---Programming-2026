#include "app.h"

int main(void) {
    double a = 0.0;
    double b = 1.0;
    double eps = 0.0001;
    int k;
    int n;
    printf("Enter k > 1: ");
    if (scanf("%d", &k) != 1 || k <= 1) {
        printf("Invalid\n");
        return 1;
    }
    printf("Enter n >= 1: ");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Invalid\n");
        return 1;
    }
    double h = (b - a) / (k - 1);

    printf("\n%10s %14s %14s %14s\n", "x", "Exact f(x)", "Series (n)", "Series (eps)");
    for (int i = 0; i < k; i++) {
        double x = a + i * h;
        double cos_x = cos(x);
        double exact = 2.0 * (cos_x * cos_x - 1.0);
        double x2_4 = 4.0 * x * x;
        double term_n = -x2_4 / 2.0;
        double sum_n = term_n;
        for (int j = 2; j <= n; j++) {
            term_n = -term_n * x2_4 / ((2.0 * j - 1.0) * (2.0 * j));
            sum_n += term_n;
        }
        double term_eps = -x2_4 / 2.0;
        double sum_eps = term_eps;
        int m = 1;
        while (fabs(term_eps) >= eps) {
            m++;
            term_eps = -term_eps * x2_4 / ((2.0 * m - 1.0) * (2.0 * m));
            sum_eps += term_eps;
        }
        printf("%10.4f %14.6f %14.6f %14.6f\n", x, exact, sum_n, sum_eps);
    }
    return 0;
}