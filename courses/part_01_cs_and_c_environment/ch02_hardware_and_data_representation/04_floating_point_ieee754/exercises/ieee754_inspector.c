#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(sizeof(float) == sizeof(uint32_t), "Ce programme suppose un float sur 32 bits");

static void inspect_float(float value, const char *label) {
    uint32_t bits = 0u;
    memcpy(&bits, &value, sizeof bits);

    uint32_t sign = (bits >> 31) & 1u;
    uint32_t exp_biased = (bits >> 23) & 0xFFu;
    uint32_t mantissa = bits & 0x7FFFFFu;

    printf("%-10s | hex = 0x%08" PRIX32 " | S = %" PRIu32 " | E = %3" PRIu32,
           label, bits, sign, exp_biased);

    if (exp_biased == 0u && mantissa == 0u) {
        printf(" (zero)     ");
    } else if (exp_biased == 0u) {
        printf(" (subnormal)");
    } else if (exp_biased == 255u && mantissa == 0u) {
        printf(" (infini)   ");
    } else if (exp_biased == 255u) {
        printf(" (NaN)      ");
    } else {
        printf(" (e = %+4d) ", (int)exp_biased - 127);
    }

    printf("| M = 0x%06" PRIX32 "\n", mantissa);
}

static bool almost_equal(double a, double b, double tolerance) {
    return fabs(a - b) <= tolerance;
}

int main(void) {
    printf("=== Decomposition IEEE 754 simple precision (float, 32 bits) ===\n");
    inspect_float(0.0f, "0.0f");
    inspect_float(-0.0f, "-0.0f");
    inspect_float(1.0f, "1.0f");
    inspect_float(-2.5f, "-2.5f");
    inspect_float(0.1f, "0.1f");
    inspect_float(INFINITY, "INFINITY");
    inspect_float(NAN, "NAN");

    printf("\n=== Erreur d'arrondi binaire (double, 64 bits) ===\n");
    double a = 0.1;
    double b = 0.2;
    double sum = a + b;
    double expected = 0.3;

    printf("0.1       = %.17g\n", a);
    printf("0.2       = %.17g\n", b);
    printf("0.1 + 0.2 = %.17g\n", sum);
    printf("0.3       = %.17g\n", expected);
    printf("Egalite stricte (0.1 + 0.2 == 0.3)      : %s\n",
           (sum == expected) ? "vrai" : "faux");
    printf("Egalite avec tolerance 1e-12 (fabs)     : %s\n",
           almost_equal(sum, expected, 1e-12) ? "vrai" : "faux");

    printf("\n=== Valeurs speciales INFINITY et NAN ===\n");
    double pos_inf = (double)INFINITY;
    double not_a_num = (double)NAN;
    printf("isinf(INFINITY) : %s\n", isinf(pos_inf) ? "vrai" : "faux");
    printf("isnan(NAN)      : %s\n", isnan(not_a_num) ? "vrai" : "faux");
    printf("NAN == NAN      : %s\n", (not_a_num == not_a_num) ? "vrai" : "faux");

    return EXIT_SUCCESS;
}
