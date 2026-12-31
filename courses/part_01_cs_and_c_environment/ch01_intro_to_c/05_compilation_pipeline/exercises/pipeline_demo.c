#include <stdio.h>

#include "math_helper.h"

int main(void) {
    int left = 4;
    int right = 7;

    int scaled = compute_scaled_sum(left, right);
    int squared = compute_square(right);

    printf("SCALE_FACTOR            = %d\n", SCALE_FACTOR);
    printf("compute_scaled_sum(%d,%d) = %d\n", left, right, scaled);
    printf("compute_square(%d)       = %d\n", right, squared);

    return 0;
}
