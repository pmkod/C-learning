#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Verification a la compilation (introduite en C11) */
_Static_assert(sizeof(uint32_t) == 4, "uint32_t doit occuper exactement 4 octets");
_Static_assert(sizeof(uint16_t) == 2, "uint16_t doit occuper exactement 2 octets");

struct sensor_config {
    uint16_t sensor_id;
    uint32_t sample_rate_hz;
    bool enabled;
};

static const char *identify_c_standard(long version) {
    if (version >= 202311L) {
        return "C23 (ISO/IEC 9899:2024)";
    }
    if (version == 201710L) {
        return "C17 / C18 (ISO/IEC 9899:2018)";
    }
    if (version == 201112L) {
        return "C11 (ISO/IEC 9899:2011)";
    }
    if (version == 199901L) {
        return "C99 (ISO/IEC 9899:1999)";
    }
    if (version == 199409L) {
        return "C95 (Amendement 1 de C90)";
    }
    return "Standard C inconnu ou intermediaire";
}

int main(void) {
#ifdef __STDC_VERSION__
    long stdc_version = __STDC_VERSION__;
    printf("__STDC_VERSION__ = %ldL\n", stdc_version);
    printf("Norme active     = %s\n", identify_c_standard(stdc_version));
#else
    printf("__STDC_VERSION__ non defini : mode C89/C90\n");
#endif

    /* Initialiseurs designes (introduits en C99) */
    struct sensor_config cfg = {
        .sensor_id = 42u,
        .sample_rate_hz = 1000u,
        .enabled = true,
    };

    /* Initialiseur designe pour un tableau (C99) */
    uint8_t thresholds[4] = {
        [0] = 10u,
        [2] = 75u,
        [3] = 95u,
    };

    printf("\nConfiguration (initialiseurs designes C99 + stdint/stdbool) :\n");
    printf("  sensor_id      = %" PRIu16 "\n", cfg.sensor_id);
    printf("  sample_rate_hz = %" PRIu32 " Hz\n", cfg.sample_rate_hz);
    printf("  enabled        = %s\n", cfg.enabled ? "true" : "false");

    printf("Seuils [0..3] : %" PRIu8 ", %" PRIu8 ", %" PRIu8 ", %" PRIu8 "\n",
           thresholds[0], thresholds[1], thresholds[2], thresholds[3]);

    return 0;
}
