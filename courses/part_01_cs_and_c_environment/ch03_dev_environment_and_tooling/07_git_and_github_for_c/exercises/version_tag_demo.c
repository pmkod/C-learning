#include <stdio.h>
#include <stdlib.h>

#ifndef APP_VERSION
#define APP_VERSION "0.0.0-dev"
#endif

#ifndef GIT_COMMIT
#define GIT_COMMIT "non-specifie"
#endif

int main(void) {
    printf("Application : version_tag_demo\n");
    printf("Version     : %s\n", APP_VERSION);
    printf("Commit Git  : %s\n", GIT_COMMIT);
    return EXIT_SUCCESS;
}
