#include "app.h"

static double f(double x) {
    return pow(2.0, x) * (x - 2.0) * (x - 2.0) - 1.0;
}

static double df(double x) {
    double ln2 = log(2.0);
    return pow(2.0, x) * ln2 * (x - 2.0) * (x - 2.0) + pow(2.0, x) * 2.0 * (x - 2.0);
}

static double bisection(double a, double b, double eps, int* iters) {
    double fa = f(a);
    double mid = a;
    *iters = 0;
    while ((b - a) > eps && *iters < 10000) {
        (*iters)++;
        mid = 0.5 * (a + b);
        double fm = f(mid);
        if (fabs(fm) < 1e-15) {
            break;
        }
        if (fa * fm <= 0.0) {
            b = mid;
        }
        else {
            a = mid;
            fa = fm;
        }
    }
    return 0.5 * (a + b);
}

static double fixed_point(double x0, double lambda, double eps, int* iters) {
    double x = x0;
    *iters = 0;
    while (*iters < 10000) {
        (*iters)++;
        double x_next = x - lambda * f(x);
        if (fabs(x_next - x) < eps) {
            x = x_next;
            break;
        }
        x = x_next;
    }
    return x;
}

static double chord_method(double a, double b, double eps, int* iters) {
    double fa = f(a);
    double fb = f(b);
    double x = a;
    double prev = x + 10.0 * eps;
    *iters = 0;
    while (fabs(x - prev) >= eps && *iters < 10000) {
        (*iters)++;
        prev = x;
        double denom = fb - fa;
        if (fabs(denom) < 1e-15) {
            break;
        }
        x = a - fa * (b - a) / denom;
        double fx = f(x);
        if (fabs(fx) < 1e-15) {
            break;
        }
        if (fa * fx < 0.0) {
            b = x;
            fb = fx;
        }
        else {
            a = x;
            fa = fx;
        }
    }
    return x;
}

static double newton_method(double x0, double eps, int* iters) {
    double x = x0;
    *iters = 0;
    while (*iters < 10000) {
        (*iters)++;
        double d = df(x);
        if (fabs(d) < 1e-15) {
            break;
        }
        double x_next = x - f(x) / d;
        if (fabs(x_next - x) < eps) {
            x = x_next;
            break;
        }
        x = x_next;
    }
    return x;
}

static double secant_method(double x0, double x1, double eps, int* iters) {
    double f0 = f(x0);
    double f1 = f(x1);
    *iters = 0;
    while (*iters < 10000) {
        (*iters)++;
        double denom = f1 - f0;
        if (fabs(denom) < 1e-15) {
            break;
        }
        double x2 = x1 - f1 * (x1 - x0) / denom;
        if (fabs(x2 - x1) < eps) {
            x1 = x2;
            break;
        }
        x0 = x1;
        f0 = f1;
        x1 = x2;
        f1 = f(x1);
    }
    return x1;
}

int main(void) {
    double eps;
    printf("Enter tolerance eps: ");
    if (scanf("%lf", &eps) != 1 || eps <= 0.0) {
        printf("Invalid tolerance.\n");
        return 1;
    }
    double intervals[2][2] = {
        { 0.0, 1.0 },
        { 2.0, 3.0 }
    };
    double lambdas[2] = { 0.25, 0.1 };
    for (int r = 0; r < 2; r++) {
        double a = intervals[r][0];
        double b = intervals[r][1];
        int it_b, it_fp, it_c, it_n, it_s;
        double root_b = bisection(a, b, eps, &it_b);
        double root_fp = fixed_point(0.5 * (a + b), lambdas[r], eps, &it_fp);
        double root_c = chord_method(a, b, eps, &it_c);
        double root_n = newton_method(0.5 * (a + b), eps, &it_n);
        double root_s = secant_method(a, b, eps, &it_s);
        printf("\nRoot %d on [%.1f, %.1f] (eps = %g):\n", r + 1, a, b, eps);
        printf("%-18s %14.8f %8d\n", "Bisection", root_b, it_b);
        printf("%-18s %14.8f %8d\n", "Fixed-point", root_fp, it_fp);
        printf("%-18s %14.8f %8d\n", "Chord", root_c, it_c);
        printf("%-18s %14.8f %8d\n", "Newton (tangent)", root_n, it_n);
        printf("%-18s %14.8f %8d\n", "Secant", root_s, it_s);
    }
    return 0;
}