#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* 4. Declaration et definition presentes : evite l'erreur de l'editeur de liens. */
static int compute_square(int value) {
    return value * value;
}

/* 2. Prototype coherent : evite les erreurs de type et de declaration implicite. */
static void print_entry(const char *label, int value, size_t index) {
    /* 3. Specificateurs de format exacts (%s, %d, %zu) : aucun avertissement -Wformat. */
    printf("[%zu] %s : %d -> carre = %d\n", index, label, value, compute_square(value));
}

int main(void) {
    /* 1. Syntaxe valide (points-virgules et accolades complets). */
    const int numbers[] = {3, 7, 11};
    const size_t count = sizeof(numbers) / sizeof(numbers[0]);

    /* 3. Variable initialisee avant lecture (evite -Wuninitialized). */
    int sum_of_squares = 0;

    for (size_t i = 0; i < count; ++i) {
        print_entry("valeur", numbers[i], i);
        sum_of_squares += compute_square(numbers[i]);
    }

    printf("Somme des carres : %d\n", sum_of_squares);
    return EXIT_SUCCESS;
}
