# 1.6. Comportement défini, dépendant de l'implémentation, non spécifié et indéfini (*Undefined Behavior*)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 1 — Introduction au langage C
- **Point du sommaire** : `1.6. Comportement défini, dépendant de l'implémentation, non spécifié et indéfini (Undefined Behavior)` (`sources/table_of_contents.md`)

---

## 1. Intuition

Pourquoi un même programme C buggé peut-il sembler « fonctionner » en `-O0` sur votre machine, puis planter ou produire un résultat absurde en `-O2` ou après une mise à jour du compilateur ? La cause presque systématique est le **comportement indéfini** (*Undefined Behavior*, abrégé **UB**).

La norme ISO C ne prescrit pas chaque détail sur chaque processeur : pour rester rapide et portable, elle classe explicitement les comportements d'un programme en **quatre catégories**. Savoir les distinguer dès le début est indispensable pour écrire du code C fiable et comprendre comment raisonnent GCC et Clang lors de l'optimisation.

---

## 2. Explication structurée

### Les 4 catégories de comportement selon la norme ISO C

| Catégorie | Définition ISO C | Exemple concret en C | Impact pour le programmeur |
| :--- | :--- | :--- | :--- |
| **1. Bien défini** (*Well-defined*) | La norme garantit un résultat unique et identique sur toute implémentation conforme. | `sizeof(char) == 1`, dépassement d'entier **non signé** (`UINT_MAX + 1u == 0u`), évaluation court-circuit de `&&` et `||`. | Code 100 % portable et prévisible. |
| **2. Dépendant de l'implémentation** (*Implementation-defined*) | Plusieurs choix sont permis, mais le compilateur/plateforme **doit choisir un comportement cohérent et le documenter**. | Taille de `int` et `long`, caractère signé ou non signé de `char`, ordre des octets (*endianness*), décalage à droite d'un entier négatif. | Acceptable si vérifié explicitement (`sizeof`, `<limits.h>`, `<stdint.h>`). |
| **3. Non spécifié** (*Unspecified*) | La norme autorise plusieurs choix sans obliger le compilateur à documenter ni à garder le même choix partout. | Ordre d'évaluation des arguments d'une fonction dans `f(g(), h())` (`g()` ou `h()` peut s'exécuter en premier). | Ne jamais écrire de code dépendant de cet ordre (éviter les effets de bord dans les arguments d'un même appel). |
| **4. Indéfini** (*Undefined Behavior*, **UB**) | La norme n'impose **aucune exigence** : le programme peut planter, sembler fonctionner, corrompre la mémoire, ou voir des branches entières supprimées par l'optimiseur. | Dépassement d'entier **signé** (`INT_MAX + 1`), accès hors bornes d'un tableau, déréférencement de `NULL`, lecture d'une variable locale non initialisée, *use-after-free*, division par zéro. | **Strictement interdit.** Un programme contenant un UB n'a plus aucune garantie de correction. |

### Pourquoi l'UB permet des optimisations agressives (et piégeuses)

En mode `-O2`, le compilateur part du postulat suivant : **« un programme C valide ne déclenche jamais d'UB »**. Il utilise cette hypothèse pour simplifier le code.

Exemple classique : si un développeur écrit naïvement `if (x + 1 < x)` sur un `int x` (signé) pour tester un dépassement **après** l'addition :
- Comme le dépassement d'un `int` signé est un UB, le compilateur a le droit de supposer que `x + 1` ne déborde jamais.
- Donc `x + 1 < x` est toujours mathématiquement faux : le compilateur en `-O2` peut **supprimer purement et simplement le `if` de sécurité** !

La règle d'or : **on vérifie toujours les conditions d'erreur AVANT que l'UB ne puisse se produire** (par exemple `if (b > 0 && a > INT_MAX - b)`).

### Comment détecter les UB pendant le développement

1. Avertissements stricts à la compilation : `-Wall -Wextra -Wpedantic`.
2. **UndefinedBehaviorSanitizer (UBSan)** : `-fsanitize=undefined` instrumente le code pour signaler à l'exécution les dépassements signés, décalages invalides, divisions par zéro et déréférencements nuls.
3. **AddressSanitizer (ASan)** : `-fsanitize=address` détecte les débordements de tampon et *use-after-free*.

---

## 3. Pratique / Code

Le programme [`exercises/safe_arithmetic_and_ub.c`](exercises/safe_arithmetic_and_ub.c) illustre les trois comportements contrôlables en pratique :
1. Inspection des caractéristiques *implementation-defined* de la machine (`CHAR_BIT`, signe de `char`, `sizeof(int)`, `sizeof(long)`).
2. Démonstration du comportement bien défini en arithmétique non signée (`UINT_MAX + 1u == 0u`).
3. Implémentation d'une fonction `safe_add_int(a, b, &sum)` qui teste le dépassement **avant** d'exécuter `a + b`, garantissant zéro UB même avec `INT_MAX` et `INT_MIN`.

```c
static bool safe_add_int(int a, int b, int *result) {
    if (result == NULL) {
        return false;
    }
    if (b > 0 && a > INT_MAX - b) {
        return false;
    }
    if (b < 0 && a < INT_MIN - b) {
        return false;
    }
    *result = a + b;
    return true;
}
```

Compilation avec UBSan et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=undefined \
  "courses/part_01_cs_and_c_environment/ch01_intro_to_c/06_behavior_categories_and_ub/exercises/safe_arithmetic_and_ub.c" \
  -o safe_arithmetic_and_ub && ./safe_arithmetic_and_ub
```

Sortie réelle vérifiée (macOS x86_64) :

```text
=== 1. Proprietes implementation-defined sur cette plateforme ===
CHAR_BIT       = 8 bits
char est signe = oui (CHAR_MIN = -128, CHAR_MAX = 127)
sizeof(int)    = 4 octets (INT_MIN = -2147483648, INT_MAX = 2147483647)
sizeof(long)   = 8 octets (LONG_MAX = 9223372036854775807)
sizeof(void *) = 8 octets

=== 2. Arithmetique non signee (comportement bien defini, modulo 2^N) ===
UINT_MAX       = 4294967295
UINT_MAX + 1u  = 0 (retour a 0 garanti par la norme ISO C)

=== 3. Addition signee verifiee avant calcul (zero UB) ===
safe_add_int(100, 250) -> OK, resultat = 350
safe_add_int(2147483647, 1) -> REFUSE (depassement signe evite)
safe_add_int(-2147483648, -1) -> REFUSE (depassement signe evite)
safe_add_int(2147483647, -10) -> OK, resultat = 2147483637
```

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Se dire « ça marche sur mon ordinateur, donc c'est bon »** | L'UB peut ne produire aucun symptôme en `-O0` et casser silencieusement en `-O2`, sur un autre compilateur ou sur une autre architecture. | Ne jamais valider l'absence d'UB par un simple test visuel : vérifier contre la norme ISO C et exécuter sous `-fsanitize=undefined` / `-fsanitize=address`. |
| **Tester un dépassement signé après coup (`if (a + b < a)`)** | L'expression `a + b` a déjà déclenché l'UB ; l'optimiseur peut supprimer le test. | Réécrire l'inégalité sans dépassement (`if (b > 0 && a > INT_MAX - b)`), ou utiliser `<stdckdint.h>` en C23. |
| **Modifier une variable deux fois dans la même expression (`i = i++ + 1;`)** | Ordre d'évaluation non séquencé → **Undefined Behavior** classique. | Écrire une seule modification par instruction (`i = i + 1;` ou `++i;`), claire et non ambiguë. |

---

## 5. Vérification

### Questions de compréhension

1. Quelle est la différence entre un comportement **dépendant de l'implémentation** (*implementation-defined*) et un comportement **indéfini** (*Undefined Behavior*) ?
2. Pourquoi `UINT_MAX + 1u` est-il parfaitement défini alors que `INT_MAX + 1` est un *Undefined Behavior* ?
3. Pourquoi le test `if (a > INT_MAX - b)` (pour `b > 0`) ne peut-il jamais provoquer de dépassement signé lui-même ?

### Mini-exercice pratique

Ajoute dans [`exercises/safe_arithmetic_and_ub.c`](exercises/safe_arithmetic_and_ub.c) une fonction `safe_sub_int(int a, int b, int *result)` qui détecte un dépassement signé **avant** de calculer `a - b` (attention aux deux cas : `b < 0 && a > INT_MAX + b`, et `b > 0 && a < INT_MIN + b`), puis teste-la sur `(INT_MIN, 1)`, `(INT_MAX, -1)` et `(100, 250)` avec `-fsanitize=undefined`.

---

## 6. À retenir

- La norme ISO C distingue 4 catégories : **bien défini**, **dépendant de l'implémentation**, **non spécifié** et **indéfini (UB)**.
- Un **Undefined Behavior** retire toute garantie sur le comportement du programme, y compris sur des instructions voisines en mode optimisé.
- Les vérifications de sécurité (bornes d'entiers, pointeurs non nuls, indices de tableaux) doivent toujours avoir lieu **avant** l'opération à risque.
- Les avertissements stricts (`-Wall -Wextra -Wpedantic`) et les sanitizers (`-fsanitize=undefined`, `-fsanitize=address`) sont des outils quotidiens pour éliminer les UB.

---

## Références

- ISO/IEC 9899:2018 (C17) — Section 3.4 (*Behavior*) et Annexe J (*Portability issues*).
- John Regehr (2010), *A Guide to Undefined Behavior in C and C++* (University of Utah).
- Robert C. Seacord, *Effective C* (No Starch Press) — Chapitre 1 et Chapitre 3.
- SEI CERT C Coding Standard — Règle `INT32-C` (*Ensure that operations on signed integers do not result in overflow*).
