#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char g_rodata_text[] = "constante en lecture seule";
static int g_data_initialized = 42;
static int g_bss_uninitialized;

static void sample_function(void) {
    /* Fonction vide servant uniquement a illustrer le segment text (code). */
}

static void print_function_address_bytes(void (*fn)(void)) {
    unsigned char raw[sizeof fn];
    memcpy(raw, &fn, sizeof fn);

    printf("Segment text (octets bruts du pointeur de fonction) : 0x");
    /* Affichage en ordre big-endian des octets du pointeur sur machine little-endian
       pour faciliter la lecture, mais la representation interne depend de l'ABI. */
    for (size_t i = sizeof raw; i > 0u; --i) {
        printf("%02x", raw[i - 1u]);
    }
    printf(" (taille = %zu octets)\n", sizeof fn);
}

static void inspect_nested_stack(const int *caller_var) {
    int nested_local = 200;
    printf("Segment stack  (variable locale fonction appelee)  : %p\n",
           (const void *)&nested_local);
    /* Comparer directement deux pointeurs vers des objets distincts avec < est UB en ISO C.
       La conversion vers uintptr_t rend la comparaison d'entiers definie. */
    uintptr_t nested_addr = (uintptr_t)&nested_local;
    uintptr_t caller_addr = (uintptr_t)caller_var;
    if (nested_addr < caller_addr) {
        printf("Direction observee de la pile : adresses decroissantes\n");
    } else {
        printf("Direction observee de la pile : adresses croissantes\n");
    }
}

int main(void) {
    int stack_local = 100;
    int *heap_value = malloc(sizeof *heap_value);
    if (heap_value == NULL) {
        fprintf(stderr, "Erreur : echec de malloc.\n");
        return EXIT_FAILURE;
    }
    *heap_value = 300;

    /* En ISO C strict (-Wpedantic), un pointeur de fonction ne se convertit pas
       directement en void *. On inspecte donc ses octets via memcpy. */
    print_function_address_bytes(sample_function);

    printf("Segment rodata (tableau const global)              : %p\n",
           (const void *)g_rodata_text);
    printf("Segment data   (globale initialisee = %d)          : %p\n",
           g_data_initialized, (const void *)&g_data_initialized);
    printf("Segment BSS    (globale non initialisee = %d)       : %p\n",
           g_bss_uninitialized, (const void *)&g_bss_uninitialized);
    printf("Segment heap   (bloc alloue par malloc = %d)      : %p\n",
           *heap_value, (const void *)heap_value);
    printf("Segment stack  (variable locale main = %d)        : %p\n",
           stack_local, (const void *)&stack_local);

    inspect_nested_stack(&stack_local);

    free(heap_value);
    return EXIT_SUCCESS;
}
