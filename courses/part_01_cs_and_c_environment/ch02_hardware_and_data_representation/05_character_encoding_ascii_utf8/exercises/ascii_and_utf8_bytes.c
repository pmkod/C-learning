#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_byte_binary(unsigned char byte) {
    for (int i = 7; i >= 0; --i) {
        putchar(((byte >> i) & 1u) ? '1' : '0');
    }
}

static void inspect_utf8_string(const char *label, const char *str, size_t code_points) {
    size_t byte_len = strlen(str);
    printf("%-10s | %zu point(s) de code | strlen = %zu octet(s) | octets :",
           label, code_points, byte_len);
    for (size_t i = 0; i < byte_len; ++i) {
        unsigned char b = (unsigned char)str[i];
        printf(" 0x%02X (", b);
        print_byte_binary(b);
        putchar(')');
    }
    putchar('\n');
}

int main(void) {
    const char ascii_samples[] = {'0', '9', 'A', 'Z', 'a', 'z', ' '};
    const size_t count = sizeof ascii_samples / sizeof ascii_samples[0];

    printf("=== Codes ASCII ===\n");
    for (size_t i = 0; i < count; ++i) {
        unsigned char c = (unsigned char)ascii_samples[i];
        printf("'%c' -> dec = %3u | hex = 0x%02X | bin = ", ascii_samples[i], c, c);
        print_byte_binary(c);
        putchar('\n');
    }

    printf("\n=== Conversion majuscule <-> minuscule (ASCII) ===\n");
    char upper = 'G';
    char lower_arith = (char)(upper + ('a' - 'A'));
    char lower_ctype = (char)tolower((unsigned char)upper);
    printf("'%c' (0x%02X) -> decalage +32 : '%c' (0x%02X) | tolower : '%c' (0x%02X)\n",
           upper, (unsigned char)upper,
           lower_arith, (unsigned char)lower_arith,
           lower_ctype, (unsigned char)lower_ctype);

    printf("\n=== Inspection des octets UTF-8 ===\n");
    inspect_utf8_string("A (ASCII)", "A", 1u);
    inspect_utf8_string("e aigu", "\xC3\xA9", 1u);          /* U+00E9 : 'é' */
    inspect_utf8_string("euro", "\xE2\x82\xAC", 1u);        /* U+20AC : '€' */
    inspect_utf8_string("Cafe", "Caf\xC3\xA9", 4u);         /* 4 caracteres, 5 octets */

    return EXIT_SUCCESS;
}
