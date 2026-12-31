#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void write_u32_be(uint8_t out[4], uint32_t value) {
    out[0] = (uint8_t)((value >> 24) & 0xFFu);
    out[1] = (uint8_t)((value >> 16) & 0xFFu);
    out[2] = (uint8_t)((value >> 8) & 0xFFu);
    out[3] = (uint8_t)(value & 0xFFu);
}

static uint32_t read_u32_be(const uint8_t in[4]) {
    return ((uint32_t)in[0] << 24)
         | ((uint32_t)in[1] << 16)
         | ((uint32_t)in[2] << 8)
         | (uint32_t)in[3];
}

int main(void) {
    const uint32_t sample = 0x12345678u;
    unsigned char raw[sizeof sample];
    memcpy(raw, &sample, sizeof sample);

    printf("Valeur logique : 0x%08" PRIX32 "\n", sample);
    printf("Octets en memoire (adresses croissantes) :\n");
    for (size_t i = 0; i < sizeof raw; ++i) {
        printf("  offset +%zu : 0x%02X\n", i, raw[i]);
    }

    if (raw[0] == 0x78u && raw[3] == 0x12u) {
        printf("Architecture detectee : little-endian (octet de poids faible en premier)\n");
    } else if (raw[0] == 0x12u && raw[3] == 0x78u) {
        printf("Architecture detectee : big-endian (octet de poids fort en premier)\n");
    } else {
        printf("Architecture detectee : ordre non standard\n");
    }

    uint8_t wire[4];
    write_u32_be(wire, sample);
    printf("\nSerialisation portable en big-endian (ordre reseau) :\n");
    printf("  wire[0..3] = %02X %02X %02X %02X\n",
           wire[0], wire[1], wire[2], wire[3]);

    uint32_t decoded = read_u32_be(wire);
    printf("Deserialisation portable : 0x%08" PRIX32 " (%s)\n",
           decoded, (decoded == sample) ? "identique" : "different");

    return EXIT_SUCCESS;
}
