# 1.3. Standards du langage C (C89/C90, C99, C11, C17, C23) et choix d'un standard moderne

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 1 — Introduction au langage C
- **Point du sommaire** : `1.3. Standards du langage C (C89/C90, C99, C11, C17, C23) et choix d'un standard moderne` (`sources/table_of_contents.md`)

---

## 1. Intuition

Il n'existe pas un seul « C » figé depuis 1972. Un tutoriel écrit pour C89 impose de déclarer toutes les variables en début de bloc, ignore `<stdint.h>` et `<stdbool.h>`, et interdit les commentaires `//`. À l'inverse, un code qui utilise des nouveautés C23 (`constexpr`, `nullptr`, `bool` sans en-tête) peut ne pas compiler sur un compilateur plus ancien déployé sur un serveur Linux LTS ou une chaîne embarquée.

Connaître les grandes révisions de la norme **ISO/IEC 9899** permet de choisir explicitement le standard cible (`-std=c17`), de savoir quelles fonctionnalités sont portables et de lire correctement du code existant écrit à différentes époques.

---

## 2. Explication structurée

### Chronologie et apports majeurs des normes ISO C

| Norme | Désignation officielle | Valeur de `__STDC_VERSION__` | Apports techniques principaux |
| :--- | :--- | :--- | :--- |
| **C89 / C90** | ANSI X3.159-1989 / ISO/IEC 9899:1990 | Non définie (ou `199409L` en C95) | Prototypes de fonctions typés, `const`, `volatile`, `void *`, bibliothèque standard unifiée. |
| **C99** | ISO/IEC 9899:1999 | `199901L` | Commentaires `//`, déclarations mélangées au code et dans `for (int i = 0; ...)`, `<stdint.h>`, `<stdbool.h>`, `<inttypes.h>`, `inline`, `restrict`, initialiseurs désignés (`.champ = x`), littéraux composés, `snprintf`, `long long`, VLA. |
| **C11** | ISO/IEC 9899:2011 | `201112L` | Modèle mémoire multithread, `<stdatomic.h>`, `<threads.h>` (optionnel), `_Static_assert`, `_Generic`, `_Alignas`/`_Alignof`, structures/unions anonymes, suppression définitive de `gets()`, VLA rendus optionnels. |
| **C17 / C18** | ISO/IEC 9899:2018 | `201710L` | Révision de maintenance : aucune nouvelle fonctionnalité majeure, mais correction de nombreux défauts (*Defect Reports*) de C11. Standard le plus stable et largement supporté aujourd'hui. |
| **C23** | ISO/IEC 9899:2024 | `202311L` | `bool`, `true`, `false`, `static_assert`, `alignas`/`alignof` deviennent des mots-clés natifs ; ajout de `nullptr`, `constexpr`, `typeof`, `#embed`, littéraux binaires `0b...`, séparateur de chiffres `1'000`, suppression de l'ancienne syntaxe K&R pour les fonctions, complément à deux obligatoire pour les entiers signés. |

### ISO C strict (`-std=c17`) vs extensions GNU (`-std=gnu17`)

Par défaut, GCC et Clang activent souvent un dialecte avec extensions GNU (`gnu17`, `gnu23`), qui autorise des constructions non standards (comme les expressions de blocs `({...})`, `typeof` avant C23 ou les tableaux de taille zéro).

- **`-std=c17 -Wpedantic`** : impose la conformité stricte à la norme ISO C17 et signale toute extension propriétaire par un avertissement.
- **`-std=gnu17`** : active les extensions GNU/POSIX ; utile uniquement si un projet les requiert volontairement.

### Quel standard choisir aujourd'hui ?

- **Pour apprendre et pour la majorité des projets portables : C17 (`-std=c17`)**. Il est supporté de manière mature par GCC, Clang et MSVC, intègre tous les outils modernes essentiels (`<stdint.h>`, `<stdbool.h>`, `_Static_assert`, `_Generic`, `<stdatomic.h>`) et évite les divergences de support encore présentes sur C23 selon les versions de compilateurs.
- **C23 (`-std=c23`)** est pertinent lorsque vous contrôlez entièrement la chaîne de compilation (GCC 14+, Clang 19+) et souhaitez bénéficier de `nullptr`, `constexpr` ou `0b...`.
- **C99 (`-std=c99`)** reste courant dans l'embarqué ancien ou les projets cherchant une compatibilité très large.

---

## 3. Pratique / Code

Le programme [`exercises/check_c_standard.c`](exercises/check_c_standard.c) vérifie à la compilation la valeur de la macro standard `__STDC_VERSION__`, utilise `_Static_assert` (C11) pour valider la taille des types dès la compilation, et exploite les initialiseurs désignés (C99) ainsi que `<stdint.h>` et `<stdbool.h>`.

```c
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

_Static_assert(sizeof(uint32_t) == 4, "uint32_t doit occuper exactement 4 octets");

struct sensor_config {
    uint16_t sensor_id;
    uint32_t sample_rate_hz;
    bool enabled;
};
```

Compilation et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g \
  "courses/part_01_cs_and_c_environment/ch01_intro_to_c/03_c_standards/exercises/check_c_standard.c" \
  -o check_c_standard && ./check_c_standard
```

Sortie réelle vérifiée :

```text
__STDC_VERSION__ = 201710L
Norme active     = C17 / C18 (ISO/IEC 9899:2018)

Configuration (initialiseurs designes C99 + stdint/stdbool) :
  sensor_id      = 42
  sample_rate_hz = 1000 Hz
  enabled        = true
Seuils [0..3] : 10, 0, 75, 95
```

Notez que dans le tableau `thresholds[4]`, l'indice `[1]` n'a pas été mentionné explicitement : la norme garantit qu'il est automatiquement initialisé à `0`.

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Omettre `-std=...` lors de la compilation** | Le standard par défaut change selon le compilateur et sa version (`gnu17`, `gnu23`, `gnu90` sur de vieux systèmes) ; un code qui compile chez vous peut échouer ailleurs. | Toujours spécifier explicitement le standard, par exemple `-std=c17`, dans les commandes, Makefiles et `CMakeLists.txt`. |
| **Utiliser des extensions GNU sans le savoir** | Un code utilisant des extensions GCC/Clang perd sa portabilité vers d'autres compilateurs (MSVC, compilateurs embarqués stricts). | Compiler avec `-Wpedantic` pour détecter immédiatement toute entorse à la norme ISO C. |
| **Suivre des habitudes C89 obsolètes (ou confondre `int f()` et `int f(void)`)** | En C89/C99/C17, `int f()` signifie « nombre non spécifié de paramètres » (pas « aucun paramètre ») ; C23 a finalement corrigé cela pour aligner `f()` sur `f(void)`. | En C17, toujours écrire `int main(void)` et `void foo(void)` lorsqu'une fonction ne prend aucun argument. |

---

## 5. Vérification

### Questions de compréhension

1. Quelle est la différence principale entre **C11** et **C17** ?
2. Quelle valeur prend la macro `__STDC_VERSION__` lorsque l'on compile avec `-std=c17` ?
3. Pourquoi recommande-t-on `-std=c17 -Wpedantic` plutôt que de laisser le dialecte par défaut du compilateur ?

### Mini-exercice pratique

Compile [`exercises/check_c_standard.c`](exercises/check_c_standard.c) successivement avec `-std=c11`, `-std=c17` et `-std=c23` (si supporté par votre compilateur) :
1. Observe comment change la ligne `__STDC_VERSION__` à l'exécution.
2. Tente ensuite de le compiler avec `-std=c99 -Wpedantic` : quelle fonctionnalité C11 déclenche une erreur ou un avertissement ?

---

## 6. À retenir

- Le C est défini par la norme internationale **ISO/IEC 9899**, révisée en **C89/C90**, **C99**, **C11**, **C17** et **C23**.
- **C17 (`-std=c17`)** est le choix par défaut recommandé pour ce parcours : moderne, stable, portable et universellement supporté.
- La macro `__STDC_VERSION__` indique à la compilation la version exacte du standard actif (`201710L` pour C17).
- Ajouter `-Wpedantic` évite de dépendre accidentellement d'extensions propriétaires du compilateur.

---

## Références

- ISO/IEC 9899:2018 (C17) et ISO/IEC 9899:2024 (C23).
- `cppreference.com` (section C) — *C language history* (`en.cppreference.com/w/c/language/history`).
- Jens Gustedt, *Modern C* (3e éd. pour C23 / 2e éd. pour C17).
- Documentation GCC — *Options Controlling C Dialect* (`-std=...`, `-Wpedantic`).
