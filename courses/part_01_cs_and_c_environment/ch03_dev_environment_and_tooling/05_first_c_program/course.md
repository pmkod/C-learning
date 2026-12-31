# 3.5. Premier programme en C (`main`, `#include`, `printf`, code de retour)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 3 — Environnement de développement et outillage de base
- **Point du sommaire** : `3.5.` Premier programme en C (`main`, `#include`, `printf`, code de retour)

---

## 1. Intuition

Un programme C minimal tient en sept lignes, mais chacune de ces lignes met en jeu un mécanisme fondamental du langage et du système d'exploitation : inclusion de déclarations par le préprocesseur (`#include`), point d'entrée normalisé invoqué par le code de démarrage C (`main`), appel à une fonction de la bibliothèque standard (`printf`), et transmission d'un statut d'exécution au processus appelant (`return EXIT_SUCCESS;`). Comprendre précisément ce que chaque ligne déclenche à la compilation et à l'exécution évite d'écrire du code par simple mémorisation.

## 2. Explication structurée

### 2.1. Anatomie ligne par ligne d'un programme C17 minimal

```text
Ligne 1 : #include <stdio.h>   ──► Préprocesseur : insère les déclarations d'E/S (dont printf)
Ligne 2 : #include <stdlib.h>  ──► Préprocesseur : insère les utilitaires généraux (EXIT_SUCCESS)
Ligne 4 : int main(void) {     ──► Définition du point d'entrée : retourne int, 0 paramètre
Ligne 5 :     printf("...\n"); ──► Appel à la libc : écrit des octets formatés sur stdout
Ligne 6 :     return EXIT_SUCCESS; ──► Retourne 0 au code de démarrage (crt0), puis au système
Ligne 7 : }                    ──► Fin du bloc de la fonction main
```

### 2.2. Les directives `#include`

Une ligne commençant par `#` est traitée par le **préprocesseur** avant l'analyse syntaxique du C.
- `#include <stdio.h>` recherche le fichier d'en-tête standard `stdio.h` dans les répertoires système du compilateur et recopie son contenu textuel dans l'unité de traduction.
- Les chevrons `<...>` désignent les en-têtes standard ou système ; les guillemets `"..."` recherchent d'abord relativement au fichier source courant (utilisés pour les en-têtes de votre propre projet).
- Un en-tête contient les **déclarations** (prototypes de fonctions, définitions de types et macros), mais pas le code compilé de `printf` : ce dernier réside dans la bibliothèque standard C (`libc`), reliée automatiquement par l'éditeur de liens.

### 2.3. La fonction `main` : signatures garanties par ISO C17

Dans un environnement hébergé (*hosted environment*, c'est-à-dire Linux, macOS, Windows), la norme ISO/IEC 9899:2018 (§5.1.2.2.1) garantit exactement deux formes standard pour `main` :

| Signature | Usage |
| :--- | :--- |
| `int main(void)` | Programme qui n'utilise pas les arguments de la ligne de commande |
| `int main(int argc, char *argv[])` | Programme qui lit ses arguments (`argc` = nombre d'arguments, `argv` = tableau de chaînes terminées par `'\0'`) |

En C17, écrire `int main(void)` plutôt que `int main()` est important : en C17, `int f()` signifie « nombre de paramètres non spécifié » (et non « zéro paramètre »), contrairement au C23 et au C++. Spécifier `void` indique explicitement que la fonction n'accepte aucun argument.

### 2.4. `printf`, la chaîne littérale et le caractère `\n`

- `"Bonjour depuis un programme C17.\n"` est une **chaîne littérale** : une suite d'octets stockée en mémoire statique en lecture seule et terminée automatiquement par l'octet nul `'\0'`.
- `\n` est une séquence d'échappement représentant le saut de ligne (*newline*, code ASCII `0x0A`).
- `printf` écrit dans le flux `stdout`, qui est généralement **tamponné par ligne** (*line-buffered*) lorsqu'il est relié à un terminal : terminer l'affichage par `\n` provoque le vidage immédiat du tampon (*flush*) vers le terminal et évite que l'invite du shell ne s'affiche collée au texte.

### 2.5. Code de retour et terminaison du processus

Avant d'entrer dans `main`, le système charge le binaire et exécute un petit code d'amorçage (`crt0` / `dyld` sur macOS, `crt1.o` sur Linux) qui prépare la pile et appelle `main`. Quand `main` exécute `return EXIT_SUCCESS;` (macro de `<stdlib.h>`, équivalente à `0`), cette valeur est transmise à `exit()`, qui vide les tampons de `<stdio.h>` ouverts puis rend le contrôle au noyau.

> Note ISO C99/C11/C17 (§5.1.2.2.3) : si l'exécution atteint la fin `}` de `main` sans instruction `return`, le standard garantit un retour implicite équivalent à `return 0;`. Cette règle est propre à `main` (et ne s'applique pas aux autres fonctions retournant une valeur) ; par clarté, écrire explicitement `return EXIT_SUCCESS;` reste une excellente habitude.

### 2.6. Portabilité macOS vs Linux

Ce programme utilise exclusivement la norme ISO C17 (`<stdio.h>`, `<stdlib.h>`). Il se compile et produit exactement le même comportement sur macOS (Apple Clang, `libSystem`) et sur Linux (GCC ou Clang, `glibc` ou `musl`).

## 3. Pratique / Code

Fichier source : [`exercises/hello_c.c`](exercises/hello_c.c)

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    printf("Bonjour depuis un programme C17.\n");
    return EXIT_SUCCESS;
}
```

### Compilation et exécution (depuis la racine du projet)

```sh
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=address,undefined \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/05_first_c_program/exercises/hello_c.c \
  -o ./hello_c && ./hello_c
echo "Code de retour : $?"
```

### Sortie réelle vérifiée

```text
Bonjour depuis un programme C17.
Code de retour : 0
```

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| Écrire `void main()` | Signature non conforme à la norme ISO C pour un environnement hébergé ; le code de retour envoyé au système devient indéterminé | Toujours utiliser `int main(void)` ou `int main(int argc, char *argv[])` |
| Appeler `printf` sans `#include <stdio.h>` | En C17, la déclaration implicite est interdite (erreur/avertissement) et appeler une fonction variadique sans prototype provoque un comportement indéfini (UB) | Inclure explicitement l'en-tête correspondant à chaque fonction utilisée |
| Oublier `\n` à la fin d'un affichage sur `stdout` | L'invite du shell peut écraser ou coller la sortie, et en cas de crash avant `exit`, la ligne peut rester bloquée dans le tampon | Terminer chaque message complet par `\n` (ou appeler `fflush(stdout)` si besoin) |
| Passer une variable utilisateur directement comme premier argument : `printf(user_str)` | Si `user_str` contient `%s` ou `%n`, `printf` lit la pile hors limites (UB et faille de sécurité critique *format string vulnerability*) | Écrire `printf("%s\n", user_str)` ou `puts(user_str)` |
| Omettre le `;` en fin d'instruction | En C, le point-virgule termine chaque instruction ; son absence déclenche une erreur de syntaxe souvent signalée à la ligne suivante | Vérifier la ligne précédente lorsqu'une erreur de syntaxe apparaît sur une ligne valide |

## 5. Vérification

### Questions de compréhension

1. Quel outil de la chaîne de compilation traite la ligne `#include <stdio.h>`, et que produit-il concrètement ?
2. Pourquoi `int main(void)` est-il préférable à `void main()` et à `int main()` en C17 ?
3. Si l'on remplace `return EXIT_SUCCESS;` par `return EXIT_FAILURE;`, que retourne `echo $?` dans le terminal après l'exécution ?

### Mini-exercice pratique

Créez une copie locale de `hello_c.c` et modifiez-la pour afficher trois lignes : votre système d'exploitation cible (par exemple une chaîne fixe), la taille en octets d'un `int` (`sizeof(int)` avec le spécificateur `%zu`) et le nom du fichier source courant grâce à la macro standard `__FILE__`. Compilez avec `-std=c17 -Wall -Wextra -Werror -Wpedantic -g` et vérifiez que le code de retour vaut `0`.

## 6. À retenir

- `#include <...>` insère les déclarations de la bibliothèque standard lors du prétraitement.
- Un programme C hébergé commence par `int main(void)` ou `int main(int argc, char *argv[])` et retourne un `int` (`EXIT_SUCCESS` ou `EXIT_FAILURE`).
- `printf` écrit sur `stdout` ; terminer par `\n` garantit le vidage du tampon sur un terminal.
- Les en-têtes `<stdio.h>` et `<stdlib.h>` sont strictement portables entre Linux et macOS.

## Références

- ISO/IEC 9899:2018 (C17), §5.1.2.2.1 (*Program startup*), §5.1.2.2.3 (*Program termination*), §7.21.6.3 (*The `printf` function*).
- K. N. King, *C Programming: A Modern Approach* (2e éd.), chapitre 2 (*C Fundamentals*).
- Jens Gustedt, *Modern C*, Level 0, section 1 (*Encounter*).
- Pages `man` : `man 3 printf`, `man 3 exit`.
