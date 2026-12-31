# 2.2. Représentation binaire, hexadécimale et octale

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.2. Représentation binaire, hexadécimale et octale` (`sources/table_of_contents.md`)

---

## 1. Intuition

Au niveau électronique, un ordinateur ne stocke que des séquences de bits (`0` et `1`). En C, lire des adresses mémoire (`0x7ff7b4bd7a40`), écrire des masques binaires (`0xFFu`), analyser un fichier binaire ou configurer des permissions POSIX (`0644`) exige de passer aisément entre la base 10 (décimal), la base 2 (binaire), la base 16 (hexadécimal) et la base 8 (octal).

L'**hexadécimal** n'est pas un type de donnée différent : c'est simplement une écriture compacte et exacte du binaire où **chaque chiffre hexadécimal représente exactement 4 bits** (un *nibble*). Deux chiffres hexadécimaux représentent donc exactement **1 octet (8 bits)**.

---

## 2. Explication structurée

### Systèmes de numération positionnels

Dans une base $b$, la valeur d'une suite de chiffres $d_{n-1} \dots d_1 d_0$ est :

$$\sum_{k=0}^{n-1} d_k \times b^k$$

| Base | Nom | Chiffres autorisés | Bits par chiffre | Préfixe littéral en C17 | Usage courant en C |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **10** | Décimal | `0`–`9` | Non entier | *(aucun)* (`42`) | Compteurs, quantités humaines. |
| **2** | Binaire | `0`, `1` | 1 bit | *(non standard en C17 ; `0b...` en C23)* | Représentation matérielle, masques bit à bit. |
| **8** | Octal | `0`–`7` | 3 bits | `0` (`052`, `0644`) | Permissions Unix (`chmod 0755`), séquences d'échappement (`\033`). |
| **16** | Hexadécimal | `0`–`9`, `A`–`F` | 4 bits | `0x` ou `0X` (`0x2A`) | Adresses mémoire, octets bruts, couleurs, masques matériels. |

### Table de correspondance directe (4 bits = 1 chiffre hexadécimal)

| Décimal | Binaire (4 bits) | Hexadécimal | | Décimal | Binaire (4 bits) | Hexadécimal |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `0` | `0000` | `0` | | `8` | `1000` | `8` |
| `1` | `0001` | `1` | | `9` | `1001` | `9` |
| `2` | `0010` | `2` | | `10` | `1010` | `A` |
| `3` | `0011` | `3` | | `11` | `1011` | `B` |
| `4` | `0100` | `4` | | `12` | `1100` | `C` |
| `5` | `0101` | `5` | | `13` | `1101` | `D` |
| `6` | `0110` | `6` | | `14` | `1110` | `E` |
| `7` | `0111` | `7` | | `15` | `1111` | `F` |

### Conversion instantanée binaire ↔ hexadécimal (sans passer par la base 10)

Pour convertir un octet `0x2A` en binaire, il suffit de convertir chaque chiffre séparément sur 4 bits :

```text
Hexadécimal :    2      A
                 |      |
Binaire     :  0010   1010  -->  0010_1010  (= 32 + 8 + 2 = 42 en décimal)
```

À l'inverse, pour un entier 32 bits `0xDEADBEEF`, on lit immédiatement les 4 octets qui le composent : `0xDE`, `0xAD`, `0xBE`, `0xEF`.

### Unités binaires vs décimales (Kio/Mio vs Ko/Mo)

En programmation système, les tailles mémoire suivent des puissances de 2 :
- **1 Kio** (*kibioctet*, KiB) = $2^{10} = 1024$ octets (vs 1 Ko = $10^3 = 1000$ octets).
- **1 Mio** (*mébioctet*, MiB) = $2^{20} = 1\,048\,576$ octets.
- **1 Gio** (*gibioctet*, GiB) = $2^{30} = 1\,073\,741\,824$ octets.

---

## 3. Pratique / Code

Le programme [`exercises/base_converter_demo.c`](exercises/base_converter_demo.c) affiche des valeurs sur 8 et 32 bits simultanément en décimal, hexadécimal, octal et binaire (groupé par 4 bits), puis vérifie que `42u`, `052u` et `0x2Au` représentent exactement le même entier en mémoire.

```c
static void print_binary(uint32_t value, unsigned int width) {
    for (unsigned int i = width; i > 0u; --i) {
        unsigned int bit_index = i - 1u;
        uint32_t bit = (value >> bit_index) & 1u;
        putchar(bit ? '1' : '0');
        if (bit_index > 0u && (bit_index % 4u) == 0u) {
            putchar('_');
        }
    }
}
```

Compilation et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g \
  "courses/part_01_cs_and_c_environment/ch02_hardware_and_data_representation/02_binary_hex_octal/exercises/base_converter_demo.c" \
  -o base_converter_demo && ./base_converter_demo
```

Sortie réelle vérifiée :

```text
=== Valeurs sur 8 bits ===
Dec :          0 | Hex : 0x00000000 | Oct : 000000000000 | Bin ( 8 bits) : 0000_0000
Dec :         10 | Hex : 0x0000000A | Oct : 000000000012 | Bin ( 8 bits) : 0000_1010
Dec :         42 | Hex : 0x0000002A | Oct : 000000000052 | Bin ( 8 bits) : 0010_1010
Dec :        255 | Hex : 0x000000FF | Oct : 000000000377 | Bin ( 8 bits) : 1111_1111

=== Valeurs sur 32 bits ===
Dec :       1024 | Hex : 0x00000400 | Oct : 000000002000 | Bin (32 bits) : 0000_0000_0000_0000_0000_0100_0000_0000
Dec :      10815 | Hex : 0x00002A3F | Oct : 000000025077 | Bin (32 bits) : 0000_0000_0000_0000_0010_1010_0011_1111
Dec : 3735928559 | Hex : 0xDEADBEEF | Oct : 033653337357 | Bin (32 bits) : 1101_1110_1010_1101_1011_1110_1110_1111

=== Equivalence des litteraux en C17 ===
42 == 052 == 0x2A : vrai (valeur = 42)
```

Remarque sur `printf` en C17 : il existe des spécificateurs standard pour décimal (`%u` / `PRIu32`), hexadécimal (`%x`/`%X` / `PRIX32`) et octal (`%o` / `PRIo32`), mais aucun spécificateur binaire avant C23 (`%b` / `%B`). D'où l'utilité de la petite fonction `print_binary`.

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Écrire un zéro en tête pour aligner un entier décimal (`int m = 012;`)** | En C, tout littéral entier commençant par `0` est interprété en **octal** : `012` vaut `10` (pas `12`), et `08` provoque une erreur de compilation. | Ne jamais mettre de zéro non significatif devant un entier décimal ; réserver le préfixe `0` aux véritables constantes octales (ex. `0644`). |
| **Utiliser des littéraux binaires `0b1010` en mode `-std=c17 -Wpedantic`** | `0b...` est une extension GCC/Clang avant C23 et déclenche un avertissement/erreur avec `-Wpedantic` en C17. | Utiliser l'hexadécimal (`0x0Au`) en C17 strict, ou cibler explicitement `-std=c23`. |
| **Croire qu'une variable « stocke de l'hexadécimal »** | En mémoire, tout est stocké en binaire. Décimal, octal et hexadécimal ne sont que des **notations** à l'écriture du code source ou à l'affichage (`printf`). | Choisir la base la plus lisible selon le contexte : décimal pour les comptes, hexadécimal pour les masques/octets/adresses, octal pour les droits POSIX. |

---

## 5. Vérification

### Questions de compréhension

1. Combien de bits représente exactement un chiffre hexadécimal ? Combien de chiffres hexadécimaux faut-il pour écrire un entier de 32 bits ?
2. Quelle est la valeur décimale du littéral C `020` ? Et celle de `0x20` ?
3. Convertir sans calculatrice `0xB7` en binaire 8 bits, puis `1100_0101` en hexadécimal.

### Mini-exercice pratique

Modifie [`exercises/base_converter_demo.c`](exercises/base_converter_demo.c) pour :
1. Ajouter dans `samples_8bit` les valeurs `15u`, `128u` et `170u` (`0xAAu`).
2. Vérifier en exécutant le programme que `170` a une alternance parfaite de bits (`1010_1010`).

---

## 6. À retenir

- En mémoire, un entier n'a qu'une seule représentation : **binaire** ; décimal, octal et hexadécimal sont des notations d'entrée/sortie.
- **1 chiffre hexadécimal = 4 bits** ; **2 chiffres hexadécimaux = 1 octet (8 bits)**.
- En C, le préfixe `0x` désigne l'hexadécimal et un `0` en tête désigne l'**octal** (source classique d'erreur sur `010`, `012`...).
- Les littéraux binaires `0b...` et le format `%b` sont standardisés en **C23**, mais absents du C17 strict.

---

## Références

- ISO/IEC 9899:2018 (C17) — Section 6.4.4.1 (*Integer constants*) et Section 7.21.6.1 (`fprintf`).
- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Section 2.1.
- K. N. King, *C Programming: A Modern Approach* (2e éd.) — Chapitre 7.
