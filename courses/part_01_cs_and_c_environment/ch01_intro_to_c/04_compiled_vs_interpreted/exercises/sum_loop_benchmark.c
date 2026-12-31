#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

/*
 * Mesure simple d'une boucle numerique en C17 portable avec clock().
 * Permet d'observer la difference de temps CPU entre -O0 (sans optimisation)
 * et -O2 (optimisations standard du compilateur).
 */
int main(void) {
    const uint64_t iterations = 50000000ULL;
    uint64_t accumulator = 0ULL;

    clock_t start = clock();
    if (start == (clock_t)-1) {
        fprintf(stderr, "Erreur : clock() indisponible.\n");
        return 1;
    }

    for (uint64_t i = 1ULL; i <= iterations; ++i) {
        accumulator += (i * 3ULL + 1ULL) ^ (i >> 2);
    }

    clock_t end = clock();
    if (end == (clock_t)-1) {
        fprintf(stderr, "Erreur : clock() indisponible.\n");
        return 1;
    }

    double elapsed_ms = ((double)(end - start) * 1000.0) / (double)CLOCKS_PER_SEC;

    printf("Iterations   : %" PRIu64 "\n", iterations);
    printf("Resultat     : %" PRIu64 "\n", accumulator);
    printf("Temps CPU    : %.2f ms (CLOCKS_PER_SEC = %ld)\n",
           elapsed_ms, (long)CLOCKS_PER_SEC);

    return 0;
}
