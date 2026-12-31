#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_u8_bits(uint8_t raw) {
    for (int i = 7; i >= 0; --i) {
        putchar(((raw >> i) & 1u) ? '1' : '0');
        if (i == 4) {
            putchar('_');
        }
    }
}

static void inspect_int8(int8_t value) {
    uint8_t raw = 0u;
    memcpy(&raw, &value, sizeof raw);
    printf("int8_t = %4" PRId8 " | octets bruts = 0x%02" PRIX8 " | binaire = ",
           value, raw);
    print_u8_bits(raw);
    putchar('\n');
}

static bool safe_add_i32(int32_t a, int32_t b, int32_t *result) {
    if (b > 0 && a > INT32_MAX - b) {
        return false;
    }
    if (b < 0 && a < INT32_MIN - b) {
        return false;
    }
    *result = a + b;
    return true;
}

static void test_safe_add(int32_t a, int32_t b) {
    int32_t res = 0;
    if (safe_add_i32(a, b, &res)) {
        printf("%" PRId32 " + %" PRId32 " = %" PRId32 " (valide)\n", a, b, res);
    } else {
        printf("%" PRId32 " + %" PRId32 " -> depassement detecte avant calcul (UB evite)\n",
               a, b);
    }
}

int main(void) {
    const int8_t values[] = {0, 1, 42, 127, -1, -42, -128};
    const size_t count = sizeof values / sizeof values[0];

    printf("=== Representation en complement a deux (int8_t) ===\n");
    for (size_t i = 0; i < count; ++i) {
        inspect_int8(values[i]);
    }

    printf("\n=== Arithmetique modulaire definie sur uint8_t ===\n");
    uint8_t u_max = UINT8_MAX;
    uint8_t u_wrap_up = (uint8_t)(u_max + 1u);
    uint8_t u_zero = 0u;
    uint8_t u_wrap_down = (uint8_t)(u_zero - 1u);
    printf("UINT8_MAX (%" PRIu8 ") + 1 -> %" PRIu8 "\n", u_max, u_wrap_up);
    printf("0 - 1 (en uint8_t)  -> %" PRIu8 "\n", u_wrap_down);

    printf("\n=== Addition securisee sur int32_t ===\n");
    test_safe_add(1000, 2500);
    test_safe_add(INT32_MAX, 1);
    test_safe_add(INT32_MIN, -1);
    test_safe_add(INT32_MAX, -100);

    return EXIT_SUCCESS;
}
