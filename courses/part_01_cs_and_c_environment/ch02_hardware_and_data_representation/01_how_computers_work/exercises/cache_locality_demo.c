#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_ROWS 2048u
#define MATRIX_COLS 2048u

static double elapsed_ms(clock_t start, clock_t end) {
    return ((double)(end - start) * 1000.0) / (double)CLOCKS_PER_SEC;
}

int main(void) {
    const size_t rows = MATRIX_ROWS;
    const size_t cols = MATRIX_COLS;
    const size_t total_elems = rows * cols;

    int *matrix = malloc(total_elems * sizeof *matrix);
    if (matrix == NULL) {
        fprintf(stderr, "Erreur : echec d'allocation memoire.\n");
        return EXIT_FAILURE;
    }

    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            matrix[r * cols + c] = (int)((r + c) & 0xFFu);
        }
    }

    /* Parcours ligne par ligne (row-major) : acces contigus en memoire */
    clock_t start_row = clock();
    int64_t sum_row = 0;
    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            sum_row += matrix[r * cols + c];
        }
    }
    clock_t end_row = clock();

    /* Parcours colonne par colonne : saut de cols * sizeof(int) octets a chaque pas */
    clock_t start_col = clock();
    int64_t sum_col = 0;
    for (size_t c = 0; c < cols; ++c) {
        for (size_t r = 0; r < rows; ++r) {
            sum_col += matrix[r * cols + c];
        }
    }
    clock_t end_col = clock();

    double row_ms = elapsed_ms(start_row, end_row);
    double col_ms = elapsed_ms(start_col, end_col);

    printf("Matrice : %zu x %zu entiers (%zu MiB)\n",
           rows, cols, (total_elems * sizeof *matrix) / (1024u * 1024u));
    printf("Parcours ligne par ligne   : somme = %" PRId64 ", temps = %.2f ms\n",
           sum_row, row_ms);
    printf("Parcours colonne par colonne : somme = %" PRId64 ", temps = %.2f ms\n",
           sum_col, col_ms);

    if (row_ms > 0.0) {
        printf("Rapport colonne / ligne    : %.2fx\n", col_ms / row_ms);
    }

    free(matrix);
    return EXIT_SUCCESS;
}
