#include "math_helper.h"

/* Fonction a liaison interne : visible uniquement dans cette unite de traduction */
static int add_internal(int a, int b) {
    return a + b;
}

int compute_scaled_sum(int a, int b) {
    return add_internal(a, b) * SCALE_FACTOR;
}

int compute_square(int x) {
    return x * x;
}
