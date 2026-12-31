# 1.5. La chaîne de compilation complète (préprocesseur, compilateur, assembleur, éditeur de liens)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 1 — Introduction au langage C
- **Point du sommaire** : `1.5. La chaîne de compilation complète (préprocesseur, compilateur, assembleur, éditeur de liens)` (`sources/table_of_contents.md`)

---

## 1. Intuition

Lorsqu'on exécute `cc main.c -o app`, on a l'impression qu'une seule étape transforme le code source en exécutable. En réalité, `cc` est un **pilote de compilation** (*compiler driver*) qui enchaîne **quatre phases distinctes** : le **préprocesseur**, le **compilateur**, l'**assembleur** et l'**éditeur de liens** (*linker*).

Distinguer ces quatre étapes n'est pas un détail théorique : dès qu'une erreur survient (`file not found`, `syntax error`, `undefined symbol`, `duplicate symbol`), savoir quelle étape a échoué vous indique immédiatement où chercher le problème (directive `#include`, syntaxe C, prototype manquant ou fichier `.c`/bibliothèque oublié à l'édition de liens).

---

## 2. Explication structurée

### Les 4 étapes du pipeline de compilation

```text
  math_helper.h         pipeline_demo.c                math_helper.c
        |                      |                              |
        +----------> [ 1. Préprocesseur (-E) ]     [ 1. Préprocesseur (-E) ]
                               | (.i)                         | (.i)
                               v                              v
                     [ 2. Compilateur (-S) ]       [ 2. Compilateur (-S) ]
                               | (.s, assembleur)             | (.s, assembleur)
                               v                              v
                     [ 3. Assembleur (-c) ]        [ 3. Assembleur (-c) ]
                               | (.o, fichier objet)          | (.o, fichier objet)
                               +--------------+---------------+
                                              |
                                              v
                                 [ 4. Éditeur de liens (ld) ] <--- libc / bibliothèques
                                              |
                                              v
                                      Binaire exécutable
```

| Étape | Outil interne | Option `cc` pour s'arrêter ici | Entrée → Sortie | Travail effectué |
| :--- | :--- | :---: | :--- | :--- |
| **1. Prétraitement** (*Preprocessing*) | `cpp` / préprocesseur intégré | `-E` | `.c` + `.h` → `.i` (texte C expansé) | Supprime les commentaires, insère le contenu des `#include`, développe les `#define`, évalue `#if`/`#ifdef`. |
| **2. Compilation** | `cc1` (GCC) / `clang -cc1` | `-S` | `.i` → `.s` (code assembleur) | Analyse lexicale, syntaxique et sémantique (types, avertissements), optimisations (`-O2`), génération d'assembleur pour l'architecture cible. |
| **3. Assemblage** | `as` / assembleur intégré | `-c` | `.s` → `.o` (fichier objet binaire) | Traduit les instructions assembleur en octets machine et construit la table des symboles définis et non résolus. |
| **4. Édition de liens** (*Linking*) | `ld` (`lld`, Apple `ld`) | *(par défaut)* | `.o` + bibliothèques → exécutable | Relie chaque appel de fonction (ex. `compute_scaled_sum`, `printf`) à sa définition réelle, fusionne les sections (`.text`, `.data`) et ajoute le code de démarrage (`crt0`). |

### Unité de traduction (*translation unit*)

Chaque fichier `.c`, une fois prétraité avec tous les fichiers `.h` qu'il inclut, forme une **unité de traduction**. Les étapes 1 à 3 s'exécutent **indépendamment pour chaque fichier `.c`** : c'est pourquoi un projet de 200 fichiers ne recompile que le fichier modifié en `.o`, puis relance rapidement l'étape 4 (édition de liens).

### Visibilité des symboles et `static`

Dans l'exemple ci-dessous :
- `compute_scaled_sum` et `compute_square` ont une **liaison externe** : ils apparaissent dans la table des symboles de `math_helper.o` et peuvent être appelés depuis `pipeline_demo.o`.
- `add_internal` est déclaré `static` : il a une **liaison interne** et reste invisible aux autres unités de traduction, évitant toute collision de noms à l'édition de liens.

---

## 3. Pratique / Code

Ce point s'appuie sur trois fichiers :
- [`exercises/math_helper.h`](exercises/math_helper.h) (interface : macro `SCALE_FACTOR` et prototypes) ;
- [`exercises/math_helper.c`](exercises/math_helper.c) (implémentation, avec une fonction `static` interne) ;
- [`exercises/pipeline_demo.c`](exercises/pipeline_demo.c) (programme appelant `compute_scaled_sum` et `compute_square`).

Extrait de `exercises/pipeline_demo.c` :

```c
#include <stdio.h>
#include "math_helper.h"

int main(void) {
    int left = 4;
    int right = 7;
    int scaled = compute_scaled_sum(left, right);
    int squared = compute_square(right);
    printf("SCALE_FACTOR            = %d\n", SCALE_FACTOR);
    printf("compute_scaled_sum(%d,%d) = %d\n", left, right, scaled);
    printf("compute_square(%d)       = %d\n", right, squared);
    return 0;
}
```

Exécution complète (en une commande) depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g \
  "courses/part_01_cs_and_c_environment/ch01_intro_to_c/05_compilation_pipeline/exercises/pipeline_demo.c" \
  "courses/part_01_cs_and_c_environment/ch01_intro_to_c/05_compilation_pipeline/exercises/math_helper.c" \
  -o pipeline_demo && ./pipeline_demo
```

Décomposition étape par étape (pour observer chaque fichier intermédiaire dans un dossier temporaire) :

```bash
DIR="courses/part_01_cs_and_c_environment/ch01_intro_to_c/05_compilation_pipeline/exercises"
# 1. Préprocesseur seul : voir SCALE_FACTOR remplacé par 10 et #include expansé
cc -std=c17 -E "$DIR/pipeline_demo.c" -o /tmp/pipeline_demo.i
# 2. Compilateur seul : produire l'assembleur
cc -std=c17 -S -O2 "$DIR/math_helper.c" -o /tmp/math_helper.s
# 3. Assembleur seul : produire les fichiers objets .o
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -c "$DIR/pipeline_demo.c" -o /tmp/pipeline_demo.o
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -c "$DIR/math_helper.c" -o /tmp/math_helper.o
# 4. Éditeur de liens : assembler l'exécutable final
cc /tmp/pipeline_demo.o /tmp/math_helper.o -o /tmp/pipeline_demo && /tmp/pipeline_demo
```

Sortie réelle vérifiée :

```text
SCALE_FACTOR            = 10
compute_scaled_sum(4,7) = 110
compute_square(7)       = 49
```

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Oublier de passer `math_helper.c` au compilateur** | `pipeline_demo.c` compile seul (grâce aux prototypes du `.h`), mais l'**éditeur de liens** échoue avec `undefined symbol: _compute_scaled_sum` (macOS) ou `undefined reference` (Linux). | Passer tous les `.c` (ou `.o`) du projet à l'édition de liens, et automatiser ensuite avec `make` ou CMake. |
| **Inclure un fichier `.c` avec `#include "math_helper.c"`** | Contourne la compilation séparée, ralentit les builds et provoque des erreurs `duplicate symbol` dès que deux fichiers l'incluent. | Ne jamais inclure de `.c` : inclure uniquement des `.h` contenant des déclarations, et compiler chaque `.c` séparément. |
| **Définir une fonction ou variable globale directement dans un `.h`** | Chaque `.c` qui inclut le `.h` redéfinit le même symbole → erreur de lien (*multiple definition*). | Mettre uniquement les prototypes et déclarations `extern` dans `.h`, et les définitions dans un seul `.c`. |

---

## 5. Vérification

### Questions de compréhension

1. Quelle option de `cc` permet de s'arrêter juste après le préprocesseur ? Après la génération d'assembleur ? Après l'assemblage en fichier objet `.o` ?
2. Si un programme échoue avec `undefined reference to 'compute_square'`, à laquelle des 4 étapes l'erreur s'est-elle produite ?
3. Pourquoi `add_internal` est-il qualifié par `static` dans `math_helper.c` ?

### Mini-exercice pratique

1. Exécute les 4 commandes séparées (`-E`, `-S`, `-c`, lien) sur les fichiers de [`exercises/`](exercises/) dans `/tmp`.
2. Lance `nm /tmp/math_helper.o` et observe la différence entre les symboles globaux (`T` : `compute_scaled_sum`, `compute_square`) et le symbole local (`t` : `add_internal`).
3. Essaie volontairement de compiler uniquement `pipeline_demo.c` sans `math_helper.c` et lis le message exact de l'éditeur de liens.

---

## 6. À retenir

- La compilation C comporte **4 étapes** : **préprocesseur (`-E`)**, **compilateur (`-S`)**, **assembleur (`-c`)** et **éditeur de liens**.
- Chaque fichier `.c` (plus ses `#include`) forme une **unité de traduction** compilée indépendamment en fichier objet `.o`.
- L'éditeur de liens assemble les `.o` et les bibliothèques (`libc`, etc.) en résolvant les références entre symboles.
- Savoir identifier l'étape qui échoue rend le diagnostic d'erreurs de build rapide et méthodique.

---

## Références

- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Section 1.2 et Chapitre 7 (« Linking »).
- K. N. King, *C Programming: A Modern Approach* (2e éd.) — Chapitres 2 et 15.
- ISO/IEC 9899:2018 (C17) — Section 5.1.1.2 (*Translation phases*).
- Documentation GCC — *Overall Options* (`-E`, `-S`, `-c`, `-o`).
