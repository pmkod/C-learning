# 3.2. Compilateurs C (`gcc` et `clang`) : installation, versions et invocation

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 3 — Environnement de développement et outillage de base
- **Point du sommaire** : `3.2.` Compilateurs C (`gcc` et `clang`) : installation, versions et invocation

---

## 1. Intuition

Un fichier `.c` est du texte lisible par un humain ; le processeur n'exécute que des instructions machine encodées en binaire. Le compilateur C est le programme qui pilote toute la traduction du code source vers un exécutable natif (préprocessing, compilation, assemblage, édition de liens). En pratique sur Unix, deux compilateurs dominent l'écosystème : **GCC** (*GNU Compiler Collection*) et **Clang** (basé sur l'infrastructure LLVM). Savoir vérifier lequel est réellement installé, quelle version est active et comment l'invoquer évite de nombreuses confusions entre Linux et macOS.

## 2. Explication structurée

### 2.1. `cc`, `gcc` et `clang` : qui est qui ?

- **`cc`** : nom générique historique (et standard POSIX dans les anciens profils, conservé par convention) pointant vers le compilateur C par défaut du système.
- **`gcc`** : compilateur du projet GNU, compilateur par défaut de la majorité des distributions Linux.
- **`clang`** : compilateur C/C++ de l'infrastructure LLVM, réputé pour la clarté de ses diagnostics et compilateur par défaut sous macOS (via Apple Clang).

> **Subtilité majeure sous macOS** : sur macOS avec Xcode Command Line Tools, `/usr/bin/gcc` n'est **pas** GNU GCC, mais un programme relais (*wrapper*) qui invoque **Apple Clang**. La commande `gcc --version` affiche explicitement `Apple clang version ...`. Pour installer le vrai GNU GCC sur macOS (si nécessaire), on passe par Homebrew (`brew install gcc`) et on l'invoque avec son numéro de version (ex. `gcc-14`), car `gcc` reste réservé au wrapper système.

### 2.2. Installation et vérification selon le système

| Système | Installation des outils C de base | Vérification de version | Compilateur réellement invoqué par `cc` |
| :--- | :--- | :--- | :--- |
| **macOS** | `xcode-select --install` | `cc --version` / `clang --version` | Apple Clang (toolchain LLVM adaptée par Apple) |
| **Debian / Ubuntu** | `sudo apt update && sudo apt install build-essential clang` | `gcc --version` / `clang --version` | GNU GCC par défaut (configurable via `update-alternatives`) |
| **Fedora / RHEL** | `sudo dnf install gcc clang make` | `gcc --version` / `clang --version` | GNU GCC par défaut |

### 2.3. Phases d'invocation du pilote de compilation

Le binaire `cc` (ou `gcc`/`clang`) est un **pilote** (*compiler driver*) qui peut exécuter toute la chaîne ou s'arrêter à une étape précise :

```text
source.c  --[-E]-->  source.i  --[-S]-->  source.s  --[-c]-->  source.o  --[link]-->  binaire
          préproc.             compil.              assembl.             édition de liens
```

| Option d'invocation | Étape effectuée | Sortie produite | Cas d'usage typique |
| :--- | :--- | :--- | :--- |
| `cc -E prog.c` | Préprocesseur uniquement | Code C après expansion des `#include` et `#define` | Déboguer une macro complexe |
| `cc -S prog.c` | Jusqu'à la génération assembleur | Fichier texte `prog.s` | Observer les instructions générées par le compilateur |
| `cc -c prog.c` | Compilation + assemblage sans linkage | Fichier objet `prog.o` | Compilation séparée de plusieurs fichiers `.c` |
| `cc prog.c -o prog` | Chaîne complète | Exécutable natif `prog` | Construire un programme prêt à exécuter |

### 2.4. Macros prédéfinies d'identification

Les compilateurs exposent des macros prédéfinies permettant d'identifier le compilateur et la norme active à la compilation :

- `__clang__`, `__clang_major__`, `__clang_minor__`, `__clang_patchlevel__` : définis par Clang (et `__apple_build_version__` spécifiquement par Apple Clang).
- `__GNUC__`, `__GNUC_MINOR__`, `__GNUC_PATCHLEVEL__` : définis par GCC — **et aussi par Clang** pour des raisons de compatibilité avec les en-têtes GNU (souvent figé à `4.2` sur Clang). Il faut donc **toujours tester `#if defined(__clang__)` avant `#elif defined(__GNUC__)`**.
- `__STDC_VERSION__` : entier long défini par la norme ISO C (`199901L` pour C99, `201112L` pour C11, `201710L` pour C17, `202311L` pour C23).

## 3. Pratique / Code

Fichier source : [`exercises/compiler_info.c`](exercises/compiler_info.c)

```c
#include <stdio.h>
#include <stdlib.h>

static const char *stdc_label(long version) {
    switch (version) {
        case 199409L: return "C95 (ISO/IEC 9899:1990/AMD1:1995)";
        case 199901L: return "C99 (ISO/IEC 9899:1999)";
        case 201112L: return "C11 (ISO/IEC 9899:2011)";
        case 201710L: return "C17 (ISO/IEC 9899:2018)";
        case 202311L: return "C23 (ISO/IEC 9899:2024)";
        default:      return "Standard inconnu ou non standard";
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
```

### Compilation et exécution (depuis la racine du projet)

```sh
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=address,undefined \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/02_c_compilers_gcc_clang/exercises/compiler_info.c \
  -o ./compiler_info && ./compiler_info
```

### Sortie réelle vérifiée (sur macOS avec Apple Clang 17)

```text
Compilateur       : Apple Clang 17.0.0 (build 17000603)
Compatibilite GCC : __GNUC__=4.2
Chaine __VERSION__: Apple LLVM 17.0.0 (clang-1700.6.3.2)
Standard C        : 201710 -> C17 (ISO/IEC 9899:2018)
Taille pointeur   : 8 octets (64 bits)
```

Sur une machine Linux équipée de GCC 13/14, la première ligne affichera `GCC 13.x.y` (ou `14.x.y`) sans ligne `Compatibilite GCC`.

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| Croire que `gcc` sur macOS exécute GNU GCC | Des options ou comportements spécifiques à GCC (ex. certaines extensions ou `-fanalyzer`) sont absents d'Apple Clang | Toujours vérifier `gcc --version` ou `cc --version` sur une nouvelle machine |
| Tester `#ifdef __GNUC__` avant `#ifdef __clang__` | Clang définit aussi `__GNUC__`, donc la branche GCC est sélectionnée par erreur sous Clang | Toujours placer `#if defined(__clang__)` avant `#elif defined(__GNUC__)` |
| Omettre `-o nom_binaire` lors de l'invocation | Le compilateur génère un fichier nommé `a.out` par défaut, facile à confondre ou à oublier | Spécifier systématiquement `-o <nom_explicite>` |
| Omettre `-std=...` | La version par défaut varie selon la version du compilateur (`gnu11`, `gnu17`, `gnu23`) et active des extensions non portables | Fixer explicitement le standard ISO (`-std=c17`) dans toute commande de compilation |
| Ne tester qu'avec un seul compilateur sur un projet portable | Certains avertissements ou extensions diffèrent entre GCC et Clang | Compiler périodiquement le projet avec GCC **et** Clang lorsque c'est possible |

## 5. Vérification

### Questions de compréhension

1. Pourquoi `compiler_info.c` teste-t-il `defined(__clang__)` avant `defined(__GNUC__)` ?
2. Quelle commande permet de vérifier sur macOS si `gcc` pointe vers Apple Clang ou vers GNU GCC ?
3. Quelle est la différence concrète entre `cc -c module.c` et `cc module.c -o module` ?

### Mini-exercice pratique

1. Compilez `compiler_info.c` une première fois avec `-std=c11`, puis avec `-std=c17` (et si votre compilateur le supporte, `-std=c23`), et observez l'évolution de la valeur de `__STDC_VERSION__`.
2. Lancez `cc -E` sur un petit fichier contenant `#define VAL 42` pour observer le résultat exact du préprocesseur.

## 6. À retenir

- `gcc` (GNU) et `clang` (LLVM) sont les deux compilateurs C de référence sur Unix ; `cc` désigne le compilateur par défaut du système.
- Sur macOS, `/usr/bin/gcc` est un wrapper vers Apple Clang ; `cc --version` lève toute ambiguïté.
- Les options `-E`, `-S` et `-c` permettent d'arrêter le pilote de compilation respectivement après le préprocesseur, la génération assembleur et l'assemblage.
- La macro normalisée `__STDC_VERSION__` confirme la version du standard ISO C effectivement activée (`201710L` pour C17).

## Références

- GCC Online Documentation, *Invoking GCC* et *Predefined Macros* (`gcc.gnu.org/onlinedocs/`).
- Clang Compiler User's Manual (`clang.llvm.org/docs/UsersManual.html`).
- Norme ISO/IEC 9899:2018 (C17), §6.10.8.1 (*Mandatory macros* : `__STDC_VERSION__`).
- K. N. King, *C Programming: A Modern Approach* (2e éd.), chapitre 2.
