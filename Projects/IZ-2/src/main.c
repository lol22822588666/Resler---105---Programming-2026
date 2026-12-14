#include "app.h"

static double eval_y(double x) {
    if (x <= -3.0) {
        return x * x - fabs(2.0 * x);
    }
    else if (x < 1.0) {
        double denom = 1.0 - x;
        if (fabs(denom) < 1e-12) {
            return NAN;
        }
        double arg = (2.0 * x) / denom;
        double t = tan(arg);
        if (fabs(t) < 1e-12) {
            return NAN;
        }
        return 1.0 / t;
    }
    else {
        return 1.0 - 2.0 * x;
    }
}

static double eval_z(double x, double y) {
    double diff = x - y;
    if (diff <= 0.0) {
        return NAN;
    }
    return (x * x * y) / pow(diff, 0.25);
}

int main(void) {
    double a1 = -4.0;
    double b1 = 2.0;
    double h1 = 0.1;
    int steps1 = (int)floor((b1 - a1) / h1 + 0.5);
    int has_min1 = 0;
    int has_max1 = 0;
    double min_y = 0.0;
    double max_y = 0.0;
    double min_y_x = 0.0;
    double max_y_x = 0.0;
    printf("Tabulation of y = f(x) on [%.2f, %.2f] with step %.2f:\n", a1, b1, h1);
    printf("%10s %16s\n", "x", "y");
    for (int i = 0; i <= steps1; i++) {
        double x = a1 + i * h1;
        if (x > b1 + 1e-9) {
            x = b1;
        }
        double y = eval_y(x);
        if (isnan(y) || isinf(y)) {
            printf("%10.4f %16s\n", x, "undef");
        }
        else {
            printf("%10.4f %16.6f\n", x, y);
            if (!has_min1 || y < min_y) {
                min_y = y;
                min_y_x = x;
                has_min1 = 1;
            }
            if (!has_max1 || y > max_y) {
                max_y = y;
                max_y_x = x;
                has_max1 = 1;
            }
        }
    }
    if (has_min1 && has_max1) {
        printf("Min y = %.6f at x = %.4f\n", min_y, min_y_x);
        printf("Max y = %.6f at x = %.4f\n\n", max_y, max_y_x);
    }
    else {
        printf("No valid values found for y = f(x).\n\n");
    }
    double a2 = 2.0;
    double b2 = 4.0;
    double hx = 0.12;
    double c2 = -1.0;
    double d2 = 1.0;
    double hy = 0.1;
    int steps_x = (int)floor((b2 - a2) / hx + 0.5);
    int steps_y = (int)floor((d2 - c2) / hy + 0.5);
    int has_min2 = 0;
    int has_max2 = 0;
    double min_z = 0.0;
    double max_z = 0.0;
    double min_z_x = 0.0;
    double min_z_y = 0.0;
    double max_z_x = 0.0;
    double max_z_y = 0.0;
    printf("Tabulation of z = f(x, y) on x in [%.2f, %.2f] (hx=%.2f), y in [%.2f, %.2f] (hy=%.2f):\n", a2, b2, hx, c2, d2, hy);
    printf("%10s %10s %16s\n", "x", "y", "z");
    for (int i = 0; i <= steps_x; i++) {
        double x = a2 + i * hx;
        if (x > b2 + 1e-9) {
            x = b2;
        }
        for (int j = 0; j <= steps_y; j++) {
            double y = c2 + j * hy;
            if (y > d2 + 1e-9) {
                y = d2;
            }
            double z = eval_z(x, y);
            if (isnan(z) || isinf(z)) {
                printf("%10.4f %10.4f %16s\n", x, y, "undef");
            }
            else {
                printf("%10.4f %10.4f %16.6f\n", x, y, z);
                if (!has_min2 || z < min_z) {
                    min_z = z;
                    min_z_x = x;
                    min_z_y = y;
                    has_min2 = 1;
                }
                if (!has_max2 || z > max_z) {
                    max_z = z;
                    max_z_x = x;
                    max_z_y = y;
                    has_max2 = 1;
                }
            }
        }
    }
    if (has_min2 && has_max2) {
        printf("Min z = %.6f at (x = %.4f, y = %.4f)\n", min_z, min_z_x, min_z_y);
        printf("Max z = %.6f at (x = %.4f, y = %.4f)\n", max_z, max_z_x, max_z_y);
    }
    else {
        printf("No valid values found for z = f(x, y).\n");
    }
    return 0;
}