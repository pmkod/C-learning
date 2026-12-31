# 2.4. Nombres à virgule flottante (norme IEEE 754, précision et erreurs d'arrondi)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.4. Nombres à virgule flottante (norme IEEE 754, précision et erreurs d'arrondi)` (`sources/table_of_contents.md`)

---

## 1. Intuition

En base 10, la fraction $1/3$ s'écrit $0{,}333333\dots$ : elle ne peut pas être représentée exactement avec un nombre fini de décimales. Le même phénomène se produit en base 2 avec une fraction pourtant simple en décimal comme `0.1` ($1/10 = 0{,}0001100110011\dots_2$).

Pour stocker des nombres réels très grands ou très petits dans 32 bits (`float`) ou 64 bits (`double`), presque tous les processeurs appliquent la norme **IEEE 754**. Comprendre son codage binaire explique immédiatement pourquoi `0.1 + 0.2 == 0.3` est faux en C, ce que sont `INFINITY` et `NAN`, et pourquoi il ne faut jamais stocker des montants financiers en `float` ou `double`.

---

## 2. Explication structurée

### Format binaire IEEE 754 (`float` 32 bits et `double` 64 bits)

Un nombre flottant IEEE 754 est codé en notation scientifique **binaire** découpée en trois champs :

```text
float (binary32 — 32 bits) :
+---+-------------------+-----------------------------------------------+
| S |   Exposant E (8)  |            Fraction / Mantisse M (23)         |
+---+-------------------+-----------------------------------------------+
 31  30               23 22                                            0
```

| Type C courant | Format IEEE 754 | Taille | Bit signe ($S$) | Exposant ($E$) | Biais | Mantisse ($M$) | Chiffres décimaux significatifs |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`float`** | `binary32` | 32 bits (4 o) | 1 bit | 8 bits | `127` | 23 bits (+1 implicite) | ~6 à 7 |
| **`double`** | `binary64` | 64 bits (8 o) | 1 bit | 11 bits | `1023` | 52 bits (+1 implicite) | ~15 à 17 |

Pour un nombre **normalisé** ($0 < E < 255$ en `binary32`), la valeur exacte est :

$$(-1)^S \times (1 + M \cdot 2^{-23}) \times 2^{E - 127}$$

Exemple concret : `-2.5f` $= -1 \times 1{,}25 \times 2^{1} = -1 \times (1 + 2^{-2}) \times 2^{128 - 127}$ :
- $S = 1$ (négatif)
- $E = 128$ (`10000000`)
- $M = 2^{-2}$ → bit de poids le plus fort après le premier bit de fraction = `0x200000`
- Mot 32 bits complet : `0xC0200000`.

### Cas spéciaux définis par IEEE 754 (`binary32`)

| Exposant $E$ | Mantisse $M$ | Signification |
| :--- | :--- | :--- |
| `0` | `0` | Zéro signé (`+0.0f` ou `-0.0f` ; en C, `+0.0 == -0.0` est vrai). |
| `0` | $\neq 0$ | Nombre **subnormal** (très proche de zéro, perte progressive de précision, évite un *underflow* brutal). |
| `1..254` | quelconque | Nombre **normalisé** standard. |
| `255` (`0xFF`) | `0` | **Infini** (`+INFINITY` ou `-INFINITY`, ex. dépassement de capacité ou `1.0 / 0.0` sous IEEE 754). |
| `255` (`0xFF`) | $\neq 0$ | **NaN** (*Not a Number*, ex. `0.0 / 0.0` ou `sqrt(-1.0)`). Propriété clé : **`NAN == NAN` est toujours faux** ; il faut utiliser `isnan(x)`. |

### Conséquences sur le calcul numérique

1. **Non-représentabilité exacte des fractions décimales** : `0.1`, `0.2`, `0.3` sont arrondis au flottant binaire le plus proche.
2. **Non-associativité** : `(a + b) + c` ne donne pas toujours exactement le même résultat que `a + (b + c)`.
3. **Absorption** : ajouter un très petit nombre à un très grand nombre (`1e16 + 1.0` en `double`) peut laisser le grand nombre inchangé, car l'écart dépasse la précision des 53 bits de mantisse.

---

## 3. Pratique / Code

Le programme [`exercises/ieee754_inspector.c`](exercises/ieee754_inspector.c) extrait les 32 bits bruts d'un `float` de façon strictement conforme à la norme ISO C (via `memcpy` vers un `uint32_t`, sans violer la règle de *strict aliasing*), décompose `S`, `E` et `M`, démontre `0.1 + 0.2 != 0.3` et teste `INFINITY` et `NAN`.

```c
static void inspect_float(float value, const char *label) {
    uint32_t bits = 0u;
    memcpy(&bits, &value, sizeof bits);

    uint32_t sign = (bits >> 31) & 1u;
    uint32_t exp_biased = (bits >> 23) & 0xFFu;
    uint32_t mantissa = bits & 0x7FFFFFu;
    ...
}
```

Compilation (avec `-lm` pour `<math.h>` sur les systèmes qui séparent `libm`) et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g \
  "courses/part_01_cs_and_c_environment/ch02_hardware_and_data_representation/04_floating_point_ieee754/exercises/ieee754_inspector.c" \
  -lm -o ieee754_inspector && ./ieee754_inspector
```

Sortie réelle vérifiée :

```text
=== Decomposition IEEE 754 simple precision (float, 32 bits) ===
0.0f       | hex = 0x00000000 | S = 0 | E =   0 (zero)     | M = 0x000000
-0.0f      | hex = 0x80000000 | S = 1 | E =   0 (zero)     | M = 0x000000
1.0f       | hex = 0x3F800000 | S = 0 | E = 127 (e =   +0) | M = 0x000000
-2.5f      | hex = 0xC0200000 | S = 1 | E = 128 (e =   +1) | M = 0x200000
0.1f       | hex = 0x3DCCCCCD | S = 0 | E = 123 (e =   -4) | M = 0x4CCCCD
INFINITY   | hex = 0x7F800000 | S = 0 | E = 255 (infini)   | M = 0x000000
NAN        | hex = 0x7FC00000 | S = 0 | E = 255 (NaN)      | M = 0x400000

=== Erreur d'arrondi binaire (double, 64 bits) ===
0.1       = 0.10000000000000001
0.2       = 0.20000000000000001
0.1 + 0.2 = 0.30000000000000004
0.3       = 0.29999999999999999
Egalite stricte (0.1 + 0.2 == 0.3)      : faux
Egalite avec tolerance 1e-12 (fabs)     : vrai

=== Valeurs speciales INFINITY et NAN ===
isinf(INFINITY) : vrai
isnan(NAN)      : vrai
NAN == NAN      : faux
```

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Comparer deux résultats flottants avec `==`** | Les arrondis binaires rendent `0.1 + 0.2 == 0.3` faux, et `NAN == NAN` toujours faux. | Comparer avec une tolérance adaptée (`fabs(a - b) <= eps`, ou tolérance relative pour grands ordres de grandeur) et tester `isnan(x)` / `isfinite(x)`. |
| **Utiliser `float` ou `double` pour de l'argent (prix, soldes)** | Des erreurs de fractions de centimes s'accumulent au fil des transactions. | Stocker les montants en **entiers de la plus petite unité** (ex. `int64_t` en centimes) ou utiliser une bibliothèque décimale dédiée. |
| **Inspecter les bits d'un `float` via `*(uint32_t *)&value`** | Violer la règle de *strict aliasing* de la norme ISO C entraîne un **Undefined Behavior** en `-O2`. | Copier les octets avec `memcpy(&bits, &value, sizeof bits)` : conforme ISO C et optimisé par GCC/Clang en une seule instruction registre. |
| **Utiliser un flottant comme compteur de boucle (`for (float x = 0.0f; x != 1.0f; x += 0.1f)`)** | `x` peut ne jamais valoir exactement `1.0f` à cause de l'arrondi → boucle infinie ou itération en trop/en moins. | Boucler avec un compteur entier (`size_t i`) et calculer `x = i * 0.1` à l'intérieur. |

---

## 5. Vérification

### Questions de compréhension

1. Quels sont les trois champs qui composent un `float` IEEE 754 (32 bits) et combien de bits occupe chacun ?
2. Pourquoi `0.1 + 0.2 == 0.3` est-il faux en C avec des `double` ?
3. Comment teste-t-on correctement en C si une variable `double x` vaut `NaN`, et pourquoi `x == NAN` échoue-t-il ?

### Mini-exercice pratique

Modifie [`exercises/ieee754_inspector.c`](exercises/ieee754_inspector.c) pour :
1. Appeler `inspect_float` sur `0.5f`, `0.25f` et `0.3f`, puis observer pourquoi `0.5f` et `0.25f` ont une mantisse exactement nulle (`0x000000`) contrairement à `0.3f`.
2. Ajouter un test montrant l'absorption : afficher `1e16 + 1.0 == 1e16` en `double`.

---

## 6. À retenir

- Les types `float` (32 bits) et `double` (64 bits) suivent en pratique la norme **IEEE 754** : **signe + exposant biaisé + mantisse**.
- La précision binaire est finie : des nombres décimaux simples (`0.1`, `0.3`) sont stockés de façon approchée.
- Ne jamais tester l'égalité stricte `==` sur des calculs flottants ; utiliser une tolérance explicite et `isnan`/`isinf`/`isfinite` (`<math.h>`).
- Pour inspecter les bits d'un flottant sans comportement indéfini, utiliser `memcpy` vers un entier non signé de même taille.

---

## Références

- Norme IEEE 754-2019 (*IEEE Standard for Floating-Point Arithmetic*).
- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Section 2.4 (« Floating Point »).
- David Goldberg (1991), *What Every Computer Scientist Should Know About Floating-Point Arithmetic*, ACM Computing Surveys.
- ISO/IEC 9899:2018 (C17) — Annexe F (IEC 60559 floating-point arithmetic) et `<math.h>`.
