#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static int sum_array(const int *values, size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; ++i) {
        total += values[i];
    }
    return total;
}

int main(void) {
    const int samples[] = {12, 18, 25, 30, 15};
    const size_t count = sizeof(samples) / sizeof(samples[0]);

    int total = sum_array(samples, count);
    double average = (double)total / (double)count;

#if defined(__OPTIMIZE__)
    const char *opt_mode = "activee (-O1/-O2/-O3/-Os)";
#else
    const char *opt_mode = "desactivee (-O0)";
#endif

#if defined(NDEBUG)
    const char *assert_mode = "desactivees (NDEBUG defini)";
#else
    const char *assert_mode = "activees (NDEBUG non defini)";
#endif

    printf("Optimisation : %s\n", opt_mode);
    printf("Assertions   : %s\n", assert_mode);
    printf("Elements     : %zu\n", count);
    printf("Somme        : %d\n", total);
    printf("Moyenne      : %.2f\n", average);

    return EXIT_SUCCESS;
}
