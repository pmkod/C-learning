#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static void print_binary(uint32_t value, unsigned int width) {
    for (unsigned int i = width; i > 0u; --i) {
        unsigned int bit_index = i - 1u;
        uint32_t bit = (value >> bit_index) & 1u;
        putchar(bit ? '1' : '0');
        if (bit_index > 0u && (bit_index % 4u) == 0u) {
            putchar('_');
        }
    }
}

static void print_representations(uint32_t value, unsigned int bit_width) {
    printf("Dec : %10" PRIu32 " | Hex : 0x%08" PRIX32 " | Oct : 0%011" PRIo32 " | Bin (%2u bits) : ",
           value, value, value, bit_width);
    print_binary(value, bit_width);
    putchar('\n');
}

int main(void) {
    const uint32_t samples_8bit[] = {0u, 10u, 42u, 255u};
    const size_t count_8 = sizeof samples_8bit / sizeof samples_8bit[0];

    printf("=== Valeurs sur 8 bits ===\n");
    for (size_t i = 0; i < count_8; ++i) {
        print_representations(samples_8bit[i], 8u);
    }

    const uint32_t samples_32bit[] = {1024u, 0x2A3Fu, 0xDEADBEEFu};
    const size_t count_32 = sizeof samples_32bit / sizeof samples_32bit[0];

    printf("\n=== Valeurs sur 32 bits ===\n");
    for (size_t i = 0; i < count_32; ++i) {
        print_representations(samples_32bit[i], 32u);
    }

    /* Les litteraux decimaux, octaux (prefixe 0) et hexadecimaux (prefixe 0x)
       produisent exactement la meme valeur binaire en memoire. */
    uint32_t lit_dec = 42u;
    uint32_t lit_oct = 052u;
    uint32_t lit_hex = 0x2Au;

    printf("\n=== Equivalence des litteraux en C17 ===\n");
    printf("42 == 052 == 0x2A : %s (valeur = %" PRIu32 ")\n",
           (lit_dec == lit_oct && lit_oct == lit_hex) ? "vrai" : "faux",
           lit_dec);

    return EXIT_SUCCESS;
}
