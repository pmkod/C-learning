# 2.3. Entiers non signés, entiers signés (complément à deux) et dépassements (*overflow*)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.3. Entiers non signés, entiers signés (complément à deux) et dépassements (overflow)` (`sources/table_of_contents.md`)

---

## 1. Intuition

Un ordinateur ne possède pas de symbole « `-` » en matériel : il ne dispose que de bits `0` et `1`. Pour représenter aussi bien des nombres positifs que des nombres négatifs sur un nombre fixe de bits (8, 16, 32 ou 64 bits), les processeurs utilisent le **complément à deux** (*two's complement*).

Comme le nombre de bits est fini, tout type entier possède une borne minimale et une borne maximale. En C, dépasser ces bornes produit deux conséquences radicalement différentes selon le signe du type : un **enroulement modulaire bien défini** pour les non signés, mais un **comportement indéfini (*Undefined Behavior*)** pour les signés.

---

## 2. Explication structurée

### Entiers non signés (*unsigned*) sur $N$ bits

Un entier non signé sur $N$ bits utilise les $N$ bits pour coder la magnitude :
- Intervalle : $[0,\; 2^N - 1]$.
- Exemples : `uint8_t` $\in [0, 255]$ ; `uint32_t` $\in [0, 4\,294\,967\,295]$.
- **Arithmétique modulaire garantie par ISO C** : toute opération qui sort de $[0, 2^N - 1]$ est réduite modulo $2^N$. Ainsi sur `uint8_t` : `255 + 1` donne `0`, et `0 - 1` donne `255`.

### Entiers signés (*signed*) et complément à deux sur $N$ bits

En complément à deux (seule représentation autorisée par C23, et universelle sur les processeurs modernes), le bit de poids fort (bit $N - 1$) a un poids **négatif** de $-2^{N-1}$, tandis que les autres bits gardent des poids positifs $2^k$ :

$$\text{valeur} = -b_{N-1} \cdot 2^{N-1} + \sum_{k=0}^{N-2} b_k \cdot 2^k$$

- Intervalle : $[-2^{N-1},\; 2^{N-1} - 1]$ (asymétrique : une valeur négative de plus que de positives).
- Exemples : `int8_t` $\in [-128, +127]$ ; `int32_t` $\in [-2\,147\,483\,648, +2\,147\,483\,647]$.

```text
Sur 8 bits (int8_t) — poids des bits : [-128] [64] [32] [16] [8] [4] [2] [1]

  +42  =  0  0  1  0  1  0  1  0   = 32 + 8 + 2 = +42
  -1   =  1  1  1  1  1  1  1  1   = -128 + 64 + 32 + 16 + 8 + 4 + 2 + 1 = -1
  -42  =  1  1  0  1  0  1  1  0   = -128 + 64 + 16 + 4 + 2 = -42
  -128 =  1  0  0  0  0  0  0  0   = -128
  +127 =  0  1  1  1  1  1  1  1   = +127
```

**Méthode rapide pour obtenir `-x` en complément à deux** : inverser tous les bits (`~x`) puis ajouter `1` (`~x + 1`).
- Pour `42` (`0010_1010`) → inversion : `1101_0101` → `+ 1` : `1101_0110` (`0xD6` = `-42`).

**Avantages matériels décisifs du complément à deux** :
1. Un **unique zéro** (`0000_0000`), contrairement au signe-magnitude qui aurait `+0` et `-0`.
2. Le même circuit additionneur matériel fonctionne pour les entiers signés et non signés.

### Tableau récapitulatif des dépassements en C

| Type | Borne min | Borne max | Effet d'un dépassement en ISO C |
| :--- | :--- | :--- | :--- |
| **`uint8_t` / `uint32_t` / `size_t`** | `0` | $2^N - 1$ | **Bien défini** : réduction modulo $2^N$ (*wrap-around*). Attention : reste souvent un bug logique (ex. `0u - 1u` dans un calcul de taille d'allocation). |
| **`int8_t` / `int32_t` / `int`** | $-2^{N-1}$ | $2^{N-1} - 1$ | **Comportement indéfini (UB)** : le compilateur peut optimiser en supposant que cela n'arrive jamais. |

Attention également à l'asymétrie : pour `int32_t`, `-INT32_MIN` (`-(-2147483648)`) vaut `+2147483648`, qui **dépasse `INT32_MAX`** (`2147483647`) et constitue donc un UB !

---

## 3. Pratique / Code

Le programme [`exercises/twos_complement_and_overflow.c`](exercises/twos_complement_and_overflow.c) :
1. Inspecte les bits exacts de valeurs `int8_t` (en recopiant l'octet dans un `uint8_t` via `memcpy`, sans UB).
2. Illustre le *wrap-around* défini de `uint8_t` (`255 + 1` et `0 - 1`).
3. Implémente `safe_add_i32` pour vérifier les bornes **avant** l'addition signée.

```c
static bool safe_add_i32(int32_t a, int32_t b, int32_t *result) {
    if (b > 0 && a > INT32_MAX - b) {
        return false;
    }
    if (b < 0 && a < INT32_MIN - b) {
        return false;
    }
    *result = a + b;
    return true;
}
```

Compilation avec UBSan et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=undefined \
  "courses/part_01_cs_and_c_environment/ch02_hardware_and_data_representation/03_integers_and_overflow/exercises/twos_complement_and_overflow.c" \
  -o twos_complement_and_overflow && ./twos_complement_and_overflow
```

Sortie réelle vérifiée :

```text
=== Representation en complement a deux (int8_t) ===
int8_t =    0 | octets bruts = 0x00 | binaire = 0000_0000
int8_t =    1 | octets bruts = 0x01 | binaire = 0000_0001
int8_t =   42 | octets bruts = 0x2A | binaire = 0010_1010
int8_t =  127 | octets bruts = 0x7F | binaire = 0111_1111
int8_t =   -1 | octets bruts = 0xFF | binaire = 1111_1111
int8_t =  -42 | octets bruts = 0xD6 | binaire = 1101_0110
int8_t = -128 | octets bruts = 0x80 | binaire = 1000_0000

=== Arithmetique modulaire definie sur uint8_t ===
UINT8_MAX (255) + 1 -> 0
0 - 1 (en uint8_t)  -> 255

=== Addition securisee sur int32_t ===
1000 + 2500 = 3500 (valide)
2147483647 + 1 -> depassement detecte avant calcul (UB evite)
-2147483648 + -1 -> depassement detecte avant calcul (UB evite)
2147483647 + -100 = 2147483547 (valide)
```

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Écrire une boucle décrémentante `for (size_t i = n - 1; i >= 0; --i)`** | `size_t` est **non signé** : après `i == 0`, `--i` vaut `SIZE_MAX`, qui est encore `>= 0` → boucle infinie et accès hors bornes. | Utiliser le patron `for (size_t i = n; i-- > 0; )` ou un indice décalé `i = width; i > 0; --i`. |
| **Comparer un `int` négatif avec un `size_t` (`-1 < sizeof(int)`)** | Par conversion arithmétique usuelle, `-1` est converti en `size_t` (`SIZE_MAX`), donc `-1 < sizeof(int)` s'évalue à **faux** (`0`). | Activer `-Wsign-compare` (inclus dans `-Wextra`) et utiliser des types de même signe lors des comparaisons. |
| **Appeler `abs(INT_MIN)` ou calculer `INT_MIN / -1`** | Le résultat mathématique (`+2147483648`) ne rentre pas dans un `int` 32 bits → **UB** (et même `SIGFPE` sur x86-64 pour `INT_MIN / -1`). | Vérifier explicitement le cas `x == INT_MIN` avant négation ou division par `-1`. |

---

## 5. Vérification

### Questions de compréhension

1. Quelle est la représentation binaire sur 8 bits en complément à deux de `-1`, `-128` et `+127` ?
2. Pourquoi l'intervalle d'un `int8_t` est-il `[-128, 127]` et non `[-127, 127]` ?
3. Pourquoi `size_t i = 0; i - 1` n'est-il pas un *Undefined Behavior*, mais constitue-t-il tout de même un piège redoutable dans les calculs de taille ou de boucles ?

### Mini-exercice pratique

Modifie [`exercises/twos_complement_and_overflow.c`](exercises/twos_complement_and_overflow.c) pour :
1. Ajouter les valeurs `-2`, `-127` et `64` dans le tableau `values[]` de `int8_t` et observer leurs motifs binaires.
2. Implémenter `safe_mul_u32(uint32_t a, uint32_t b, uint32_t *result)` qui détecte un *wrap-around* avant de calculer `a * b` (indice : si `b != 0 && a > UINT32_MAX / b`, il y a dépassement).

---

## 6. À retenir

- Les entiers non signés sur $N$ bits couvrent $[0, 2^N - 1]$ avec une arithmétique **modulaire bien définie** en ISO C.
- Les entiers signés utilisent le **complément à deux**, couvrant $[-2^{N-1}, 2^{N-1} - 1]$ avec un unique zéro et une asymétrie de `1` du côté négatif.
- Tout dépassement sur un entier **signé** est un **Undefined Behavior** ; il doit toujours être prévenu **avant** l'opération.
- Mélanger entiers signés et non signés ou décrémenter un `size_t` sous zéro sont deux sources très fréquentes de bugs silencieux en C.

---

## Références

- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Sections 2.2 et 2.3.
- ISO/IEC 9899:2018 (C17) — Section 6.2.6.2 (*Integer types*) et Section 6.5 (*Expressions*).
- ISO/IEC 9899:2024 (C23) — Normalisation obligatoire du complément à deux et `<stdckdint.h>`.
- SEI CERT C Coding Standard — Règles `INT30-C` et `INT32-C`.
