#include <stdio.h>
#include <stdlib.h>

static const char *stdc_label(long version) {
    switch (version) {
        case 199409L:
            return "C95 (ISO/IEC 9899:1990/AMD1:1995)";
        case 199901L:
            return "C99 (ISO/IEC 9899:1999)";
        case 201112L:
            return "C11 (ISO/IEC 9899:2011)";
        case 201710L:
            return "C17 (ISO/IEC 9899:2018)";
        case 202311L:
            return "C23 (ISO/IEC 9899:2024)";
        default:
            return "Standard inconnu ou non standard";
    }
}

int main(void) {
#if defined(__clang__)
#if defined(__apple_build_version__)
    printf("Compilateur       : Apple Clang %d.%d.%d (build %d)\n",
           __clang_major__, __clang_minor__, __clang_patchlevel__,
           __apple_build_version__);
#else
    printf("Compilateur       : LLVM Clang %d.%d.%d\n",
           __clang_major__, __clang_minor__, __clang_patchlevel__);
#endif
    /* Remarque : Clang definit aussi __GNUC__ pour la compatibilite GCC. */
    printf("Compatibilite GCC : __GNUC__=%d.%d\n", __GNUC__, __GNUC_MINOR__);
#elif defined(__GNUC__)
    printf("Compilateur       : GCC %d.%d.%d\n",
           __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__);
#else
    printf("Compilateur       : Autre compilateur C\n");
#endif

#if defined(__VERSION__)
    printf("Chaine __VERSION__: %s\n", __VERSION__);
#endif

#if defined(__STDC_VERSION__)
    printf("Standard C        : %ld -> %s\n",
           __STDC_VERSION__, stdc_label(__STDC_VERSION__));
#else
    printf("Standard C        : C89/C90 (__STDC_VERSION__ non defini)\n");
#endif

    printf("Taille pointeur   : %zu octets (%zu bits)\n",
           sizeof(void *), sizeof(void *) * 8U);

    return EXIT_SUCCESS;
}
