#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

/*
 * Addition signee sure : detecte un depassement AVANT d'effectuer (a + b),
 * afin d'eviter tout comportement indefini (Undefined Behavior).
 * Retourne true si le resultat tient dans un int, false sinon.
 */
static bool safe_add_int(int a, int b, int *result) {
    if (result == NULL) {
        return false;
    }
    if (b > 0 && a > INT_MAX - b) {
        return false;
    }
    if (b < 0 && a < INT_MIN - b) {
        return false;
    }
    *result = a + b;
    return true;
}

static void test_addition(int a, int b) {
    int sum = 0;
    if (safe_add_int(a, b, &sum)) {
        printf("safe_add_int(%d, %d) -> OK, resultat = %d\n", a, b, sum);
    } else {
        printf("safe_add_int(%d, %d) -> REFUSE (depassement signe evite)\n", a, b);
    }
}

int main(void) {
    printf("=== 1. Proprietes implementation-defined sur cette plateforme ===\n");
    printf("CHAR_BIT       = %d bits\n", CHAR_BIT);
    printf("char est signe = %s (CHAR_MIN = %d, CHAR_MAX = %d)\n",
           (CHAR_MIN < 0) ? "oui" : "non", CHAR_MIN, CHAR_MAX);
    printf("sizeof(int)    = %zu octets (INT_MIN = %d, INT_MAX = %d)\n",
           sizeof(int), INT_MIN, INT_MAX);
    printf("sizeof(long)   = %zu octets (LONG_MAX = %ld)\n",
           sizeof(long), LONG_MAX);
    printf("sizeof(void *) = %zu octets\n", sizeof(void *));

    printf("\n=== 2. Arithmetique non signee (comportement bien defini, modulo 2^N) ===\n");
    unsigned int u_max = UINT_MAX;
    unsigned int u_wrapped = u_max + 1u;
    printf("UINT_MAX       = %u\n", u_max);
    printf("UINT_MAX + 1u  = %u (retour a 0 garanti par la norme ISO C)\n", u_wrapped);

    printf("\n=== 3. Addition signee verifiee avant calcul (zero UB) ===\n");
    test_addition(100, 250);
    test_addition(INT_MAX, 1);
    test_addition(INT_MIN, -1);
    test_addition(INT_MAX, -10);

    return 0;
}
