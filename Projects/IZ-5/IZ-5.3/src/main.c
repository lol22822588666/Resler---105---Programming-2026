#include "app.h"

static double f(double x) {
    return x * cos(x * x);
}

static double left_rect(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += f(a + i * h);
    }
    return h * sum;
}

static double right_rect(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 1; i <= n; i++) {
        sum += f(a + i * h);
    }
    return h * sum;
}

static double mid_rect(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += f(a + (i + 0.5) * h);
    }
    return h * sum;
}

static double trapezoid(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.5 * (f(a) + f(b));
    for (int i = 1; i < n; i++) {
        sum += f(a + i * h);
    }
    return h * sum;
}

static double simpson(double a, double b, int n) {
    if (n % 2 != 0) {
        n++;
    }
    double h = (b - a) / n;
    double sum = f(a) + f(b);
    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        sum += (i % 2 == 0 ? 2.0 : 4.0) * f(x);
    }
    return (h / 3.0) * sum;
}

int main(void) {
    double pi = acos(-1.0);
    double a = 0.0;
    double b = pi / 2.0;
    double eps = 1e-7;
    double exact = 0.5 * sin((pi * pi) / 4.0);
    int n_left = 2;
    double res_left = left_rect(a, b, n_left);
    while (fabs(left_rect(a, b, n_left * 2) - res_left) > eps && n_left < 100000000) {
        n_left *= 2;
        res_left = left_rect(a, b, n_left);
    }
    res_left = left_rect(a, b, n_left * 2);
    n_left *= 2;
    int n_right = 2;
    double res_right = right_rect(a, b, n_right);
    while (fabs(right_rect(a, b, n_right * 2) - res_right) > eps && n_right < 100000000) {
        n_right *= 2;
        res_right = right_rect(a, b, n_right);
    }
    res_right = right_rect(a, b, n_right * 2);
    n_right *= 2;
    int n_mid = 2;
    double res_mid = mid_rect(a, b, n_mid);
    while (fabs(mid_rect(a, b, n_mid * 2) - res_mid) > eps && n_mid < 100000000) {
        n_mid *= 2;
        res_mid = mid_rect(a, b, n_mid);
    }
    res_mid = mid_rect(a, b, n_mid * 2);
    n_mid *= 2;
    int n_trap = 2;
    double res_trap = trapezoid(a, b, n_trap);
    while (fabs(trapezoid(a, b, n_trap * 2) - res_trap) > eps && n_trap < 100000000) {
        n_trap *= 2;
        res_trap = trapezoid(a, b, n_trap);
    }
    res_trap = trapezoid(a, b, n_trap * 2);
    n_trap *= 2;
    int n_simp = 2;
    double res_simp = simpson(a, b, n_simp);
    while (fabs(simpson(a, b, n_simp * 2) - res_simp) > eps && n_simp < 100000000) {
        n_simp *= 2;
        res_simp = simpson(a, b, n_simp);
    }
    res_simp = simpson(a, b, n_simp * 2);
    n_simp *= 2;
    printf("Exact analytical value: %.10f\n\n", exact);
    printf("%-22s %14s %14s %10s\n", "Method", "Result", "Abs Error", "N steps");
    printf("%-22s %14.10f %14.2e %10d\n", "Left rectangles", res_left, fabs(res_left - exact), n_left);
    printf("%-22s %14.10f %14.2e %10d\n", "Right rectangles", res_right, fabs(res_right - exact), n_right);
    printf("%-22s %14.10f %14.2e %10d\n", "Midpoint rectangles", res_mid, fabs(res_mid - exact), n_mid);
    printf("%-22s %14.10f %14.2e %10d\n", "Trapezoid", res_trap, fabs(res_trap - exact), n_trap);
    printf("%-22s %14.10f %14.2e %10d\n", "Simpson (parabolas)", res_simp, fabs(res_simp - exact), n_simp);
    return 0;
}