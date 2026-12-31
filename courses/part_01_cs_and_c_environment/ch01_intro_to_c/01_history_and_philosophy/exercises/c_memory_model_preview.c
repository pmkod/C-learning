#include <stdint.h>
#include <stdio.h>

/*
 * Démonstration du contrôle direct offert par le C sur la mémoire :
 * - taille exacte des types en octets (sizeof) ;
 * - adresses mémoire des variables locales sur la pile (%p) ;
 * - disposition contiguë des éléments d'un tableau ;
 * - inspection octet par octet d'un entier 32 bits via unsigned char.
 */
int main(void) {
    char letter = 'C';
    int year = 1972;
    double pi_approx = 3.141592653589793;
    int values[3] = {10, 20, 30};
    uint32_t sample = 0x12345678u;

    printf("=== Tailles des types fondamentaux (en octets) ===\n");
    printf("sizeof(char)   = %zu\n", sizeof(char));
    printf("sizeof(int)    = %zu\n", sizeof(int));
    printf("sizeof(double) = %zu\n", sizeof(double));
    printf("sizeof(void *) = %zu\n", sizeof(void *));

    printf("\n=== Valeurs et adresses memoire (pile) ===\n");
    printf("letter    : valeur='%c', adresse=%p, taille=%zu\n",
           letter, (const void *)&letter, sizeof(letter));
    printf("year      : valeur=%d, adresse=%p, taille=%zu\n",
           year, (const void *)&year, sizeof(year));
    printf("pi_approx : valeur=%.6f, adresse=%p, taille=%zu\n",
           pi_approx, (const void *)&pi_approx, sizeof(pi_approx));

    printf("\n=== Disposition contigue d'un tableau d'entiers ===\n");
    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        printf("values[%zu] : valeur=%d, adresse=%p\n",
               i, values[i], (const void *)&values[i]);
    }

    printf("\n=== Representation en octets de uint32_t (0x%08X) ===\n", sample);
    const unsigned char *bytes = (const unsigned char *)&sample;
    for (size_t i = 0; i < sizeof(sample); ++i) {
        printf("octet[%zu] a l'adresse %p : 0x%02X\n",
               i, (const void *)(bytes + i), bytes[i]);
    }

    return 0;
}
