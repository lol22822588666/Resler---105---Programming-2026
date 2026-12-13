#include "app.h"

static double cross_product(double ax, double ay, double bx, double by, double cx, double cy) {
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

static int on_segment(double ax, double ay, double bx, double by, double cx, double cy) {
    double eps = 1e-9;
    if (cx >= fmin(ax, bx) - eps && cx <= fmax(ax, bx) + eps &&
        cy >= fmin(ay, by) - eps && cy <= fmax(ay, by) + eps) {
        return 1;
    }
    return 0;
}

int main(void) {
    double x1, y1, x2, y2;
    double x3, y3, x4, y4;
    printf("Enter A1 (x1 y1): ");
    if (scanf("%lf %lf", &x1, &y1) != 2) {
        printf("Invalid input for A1.\n");
        return 1;
    }
    printf("Enter B1 (x2 y2): ");
    if (scanf("%lf %lf", &x2, &y2) != 2) {
        printf("Invalid input for B1.\n");
        return 1;
    }
    printf("Enter A2 (x3 y3): ");
    if (scanf("%lf %lf", &x3, &y3) != 2) {
        printf("Invalid input for A2.\n");
        return 1;
    }
    printf("Enter B2 (x4 y4): ");
    if (scanf("%lf %lf", &x4, &y4) != 2) {
        printf("Invalid input for B2.\n");
        return 1;
    }
    double d1 = cross_product(x3, y3, x4, y4, x1, y1);
    double d2 = cross_product(x3, y3, x4, y4, x2, y2);
    double d3 = cross_product(x1, y1, x2, y2, x3, y3);
    double d4 = cross_product(x1, y1, x2, y2, x4, y4);
    double eps = 1e-9;
    int intersect = 0;
    if (((d1 > eps && d2 < -eps) || (d1 < -eps && d2 > eps)) &&
        ((d3 > eps && d4 < -eps) || (d3 < -eps && d4 > eps))) {
        intersect = 1;
    }
    else if (fabs(d1) <= eps && on_segment(x3, y3, x4, y4, x1, y1)) {
        intersect = 1;
    }
    else if (fabs(d2) <= eps && on_segment(x3, y3, x4, y4, x2, y2)) {
        intersect = 1;
    }
    else if (fabs(d3) <= eps && on_segment(x1, y1, x2, y2, x3, y3)) {
        intersect = 1;
    }
    else if (fabs(d4) <= eps && on_segment(x1, y1, x2, y2, x4, y4)) {
        intersect = 1;
    }
    if (intersect) {
        printf("Lines intersect.\n");
    }
    else {
        printf("Lines don't intersect.\n");
    }
    return 0;
}