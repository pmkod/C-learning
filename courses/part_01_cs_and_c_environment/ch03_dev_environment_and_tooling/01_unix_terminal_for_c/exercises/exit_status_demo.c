#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2 || argv[1][0] == '\0') {
        fprintf(stderr, "Erreur : un argument non vide est requis.\n");
        fprintf(stderr, "Usage  : %s <identifiant>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("Statut      : OK\n");
    printf("Identifiant : %s\n", argv[1]);
    return EXIT_SUCCESS;
}
