# 3.3. Options de compilation essentielles (`-std=c17`, `-Wall`, `-Wextra`, `-Werror`, `-Wpedantic`, `-O0`/`-O2`, `-g`)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 3 — Environnement de développement et outillage de base
- **Point du sommaire** : `3.3.` Options de compilation essentielles (`-std=c17`, `-Wall`, `-Wextra`, `-Werror`, `-Wpedantic`, `-O0`/`-O2`, `-g`)

---

## 1. Intuition

Par défaut, `cc prog.c -o prog` compile de manière permissive : il active des extensions non standard, passe sous silence de nombreuses erreurs potentielles (variables non initialisées, comparaisons signé/non signé, spécificateurs `printf` erronés), n'optimise pas le code et n'inclut pas les informations de débogage. En C, où le langage ne vérifie ni les bornes de tableaux ni la validité des pointeurs à l'exécution, les options de compilation constituent votre première ligne de défense statique et déterminent le comportement exact du binaire produit (débogage vs production).

## 2. Explication structurée

### 2.1. Tableau de référence des options essentielles

| Option | Catégorie | Effet technique précis |
| :--- | :--- | :--- |
| `-std=c17` | Standard | Impose la norme ISO C17 (`__STDC_VERSION__ == 201710L`) et désactive les extensions GNU (`gnu17`) |
| `-Wall` | Avertissements | Active un premier jeu large d'avertissements courants (format `printf`, variables inutilisées/non initialisées, retour manquant) ; malgré son nom, n'active **pas** tous les avertissements |
| `-Wextra` | Avertissements | Active des diagnostics supplémentaires (comparaisons signé/non signé, paramètres inutilisés, initialiseurs incomplets) |
| `-Wpedantic` | Conformité ISO | Signale les extensions spécifiques au compilateur qui s'écartent strictement de la norme ISO C choisie |
| `-Werror` | Rigueur | Transforme tout avertissement en erreur bloquante (la compilation échoue tant qu'un avertissement subsiste) |
| `-O0` | Optimisation | Désactive les optimisations (valeur par défaut) : correspondance directe entre lignes C et instructions machine |
| `-O2` | Optimisation | Active les optimisations sûres et éprouvées (enchaînement dans les registres, *inlining*, élimination de code mort) sans augmenter excessivement la taille du binaire |
| `-g` | Débogage | Génère les tables de symboles DWARF (liant adresses machine, fichiers, numéros de ligne et variables pour `lldb`/`gdb`) |
| `-fsanitize=address,undefined` | Sanitizers | Instrumente le binaire pour détecter à l'exécution les bugs mémoire (ASan) et comportements indéfinis (UBSan) |

### 2.2. Niveaux d'optimisation et profils de compilation

Le compilateur propose plusieurs niveaux d'optimisation :
- **`-O0`** : compilation rapide, pas de réordonnancement agressif, idéal avec `-g` pour exécuter pas à pas dans `lldb` ou `gdb`.
- **`-Og`** (GCC et Clang récent) : optimisations légères conçues pour préserver une expérience de débogage fidèle.
- **`-O2`** : standard pour les builds *release* ; bon compromis entre performance, temps de compilation et taille de binaire.
- **`-O3`** : ajoute des optimisations plus agressives (vectorisation automatique, déroulage de boucles) ; doit être mesuré car il peut parfois augmenter la taille du code et nuire aux caches CPU.
- **`-Os`** / **`-Oz`** : optimise pour réduire la taille du binaire (utile en embarqué).

| Profil | Commande type | Objectif |
| :--- | :--- | :--- |
| **Développement / Débogage** | `cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -O0 -fsanitize=address,undefined ...` | Détecter tôt les bugs statiques et dynamiques, déboguer facilement |
| **Release / Production** | `cc -std=c17 -Wall -Wextra -Wpedantic -O2 -DNDEBUG ...` | Exécutable performant ; `-DNDEBUG` désactive les `assert()` de `<assert.h>` |

### 2.3. Remarque importante : `-O2` et détection d'avertissements

Certaines analyses de flux de données du compilateur (comme la détection de lecture de variable non initialisée sur certaines branches) ne tournent complètement qu'avec `-O1` ou `-O2`. De plus, `-O2` exploite l'hypothèse qu'aucun *Undefined Behavior* (UB) n'existe dans le programme : un bug caché sous `-O0` peut se manifester violemment sous `-O2`.

### 2.4. Différences macOS vs Linux

- **Informations de débogage (`-g`)** : sur Linux (format ELF), les sections DWARF sont intégrées au binaire exécutable. Sur macOS (format Mach-O), le compilateur/linker génère souvent un répertoire séparé `<binaire>.dSYM` contenant les symboles de débogage.
- **Sanitizers** : `-fsanitize=address,undefined` est disponible sous GCC (Linux) et Clang (Linux et macOS). La détection de fuites mémoire (*LeakSanitizer*) est activée par défaut avec ASan sur Linux x86_64/ARM64, alors qu'elle n'est pas toujours supportée par Apple Clang sur macOS (où l'on utilise l'outil système `leaks` ou Instruments).

## 3. Pratique / Code

Fichier source : [`exercises/flags_practice.c`](exercises/flags_practice.c)

```c
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static int sum_array(const int *values, size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; ++i) {
        total += values[i];
    }
    return total;
}

int main(void) {
    const int samples[] = {12, 18, 25, 30, 15};
    const size_t count = sizeof(samples) / sizeof(samples[0]);

    int total = sum_array(samples, count);
    double average = (double)total / (double)count;

#if defined(__OPTIMIZE__)
    const char *opt_mode = "activee (-O1/-O2/-O3/-Os)";
#else
    const char *opt_mode = "desactivee (-O0)";
#endif

#if defined(NDEBUG)
    const char *assert_mode = "desactivees (NDEBUG defini)";
#else
    const char *assert_mode = "activees (NDEBUG non defini)";
#endif

    printf("Optimisation : %s\n", opt_mode);
    printf("Assertions   : %s\n", assert_mode);
    printf("Elements     : %zu\n", count);
    printf("Somme        : %d\n", total);
    printf("Moyenne      : %.2f\n", average);
    return EXIT_SUCCESS;
}
```

### Compilation et exécution (depuis la racine du projet)

Build **debug** (avec sanitizers) :
```sh
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=address,undefined \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/03_compiler_flags/exercises/flags_practice.c \
  -o ./flags_practice && ./flags_practice
```

Build **release** :
```sh
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -O2 -DNDEBUG \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/03_compiler_flags/exercises/flags_practice.c \
  -o ./flags_practice_rel && ./flags_practice_rel
```

### Sorties réelles vérifiées

Build **debug** :
```text
Optimisation : desactivee (-O0)
Assertions   : activees (NDEBUG non defini)
Elements     : 5
Somme        : 100
Moyenne      : 20.00
```

Build **release** :
```text
Optimisation : activee (-O1/-O2/-O3/-Os)
Assertions   : desactivees (NDEBUG defini)
Elements     : 5
Somme        : 100
Moyenne      : 20.00
```

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| Compiler sans `-Wall -Wextra` | Le compilateur accepte silencieusement des bugs graves (mauvais format `printf`, variable non initialisée, troncature implicite) | Toujours activer au minimum `-std=c17 -Wall -Wextra -Wpedantic` |
| Mettre `-Werror` dans un script distribué à des utilisateurs finaux | Une version plus récente du compilateur ajoute de nouveaux avertissements et casse la compilation chez l'utilisateur | Activer `-Werror` en développement local et en CI, mais le rendre optionnel pour les builds distribués |
| Masquer un avertissement par un cast aveugle | Un cast force le compilateur à se taire sans corriger le problème de type (ex. indice `int` négatif converti en `size_t`) | Corriger le type racine (`size_t` dès la déclaration) plutôt que de forcer un cast |
| Laisser des effets de bord dans `assert(f())` | En build release avec `-DNDEBUG`, l'appel `f()` disparaît complètement du code compilé | N'écrire dans `assert(...)` que des vérifications pures sans effet de bord |
| Déboguer un binaire compilé avec `-O2` sans `-g` | Variables optimisées hors mémoire, sauts de lignes imprévisibles et absence de noms de symboles | Utiliser `-g -O0` (ou `-g -Og`) pour le débogage interactif |

## 5. Vérification

### Questions de compréhension

1. Pourquoi `-Wall` ne suffit-il pas à activer tous les avertissements utiles de GCC et Clang ?
2. Quel est l'effet combiné de `-O2` et `-DNDEBUG` par rapport à `-O0 -g` ?
3. Pourquoi `flags_practice.c` déclare-t-il l'indice de boucle `i` avec le type `size_t` au lieu de `int` ?

### Mini-exercice pratique

1. Dans une copie temporaire de `flags_practice.c`, remplacez `size_t i = 0` par `int i = 0` et compilez avec `-std=c17 -Wall -Wextra -Werror -Wpedantic`. Identifiez le nom exact de l'avertissement déclenché (`-Wsign-compare`).
2. Testez aussi la suppression du cast `(double)` dans `total / count` et observez la différence de résultat (division entière vs division flottante).

## 6. À retenir

- La base recommandée en apprentissage et développement C17 est : `-std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=address,undefined`.
- `-std=c17` et `-Wpedantic` assurent la conformité ISO C ; `-Wall`, `-Wextra` et `-Werror` imposent une hygiène statique stricte.
- `-O0 -g` sert au débogage fidèle ; `-O2 -DNDEBUG` sert aux builds de production.
- Ne jamais ignorer ni contourner aveuglément un avertissement : chaque diagnostic pointe un risque concret de bug ou de non-portabilité.

## Références

- GCC Online Documentation, *Options to Request or Suppress Warnings* et *Options That Control Optimization* (`gcc.gnu.org/onlinedocs/gcc/`).
- Clang Documentation, *Diagnostic Flags in Clang* (`clang.llvm.org/docs/DiagnosticsReference.html`).
- Jens Gustedt, *Modern C*, Level 0 & Level 1 (compilation stricte et standard C17).
- Robert C. Seacord, *Effective C* (2e éd.), chapitre 1 et chapitre 11 (débogage, tests et sanitizers).
