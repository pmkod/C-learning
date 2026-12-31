# 2.5. Encodage des caractères (ASCII et aperçu d'UTF-8)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.5. Encodage des caractères (ASCII et aperçu d'UTF-8)` (`sources/table_of_contents.md`)

---

## 1. Intuition

En mémoire, un ordinateur ne stocke pas de lettres : il ne stocke que des nombres entiers. Un **encodage de caractères** est une table de correspondance conventionnelle qui associe chaque caractère à un nombre (et à une séquence d'octets).

En langage C, le type `char` est un entier de **1 octet** (`sizeof(char) == 1`). Pendant longtemps, `1 char == 1 caractère` était vrai en **ASCII** (anglais pur). Avec **UTF-8**, qui est aujourd'hui l'encodage universel sur Unix, macOS et le Web, un caractère accentué (`'é'`) ou un symbole (`'€'`) occupe **plusieurs octets** : en C, `strlen("Café")` renvoie `5` (le nombre d'octets), et non `4` (le nombre de caractères affichés). Comprendre cette distinction évite immédiatement de corrompre des chaînes de texte.

---

## 2. Explication structurée

### ASCII (7 bits, codes `0` à `127`)

Le standard **ASCII** (*American Standard Code for Information Interchange*) code 128 caractères sur les valeurs `0x00` à `0x7F` (bit de poids fort toujours à `0`) :

| Plage décimale | Plage hexadécimale | Catégorie | Repères utiles |
| :--- | :--- | :--- | :--- |
| `0` – `31` et `127` | `0x00` – `0x1F`, `0x7F` | Caractères de contrôle | `0` (`'\0'` nul), `9` (`'\t'`), `10` (`'\n'`), `13` (`'\r'`), `27` (`ESC`). |
| `32` | `0x20` | Espace | `' '` |
| `48` – `57` | `0x30` – `0x39` | Chiffres `'0'` à `'9'` | `'0' == 48` ; la valeur numérique d'un chiffre `c` est `c - '0'`. |
| `65` – `90` | `0x41` – `0x5A` | Majuscules `'A'` à `'Z'` | `'A' == 65` (`0x41`). |
| `97` – `122` | `0x61` – `0x7A` | Minuscules `'a'` à `'z'` | `'a' == 97` (`0x61`), soit exactement `'A' + 32` (1 bit de différence : bit 5). |

### Unicode et encodage UTF-8 (RFC 3629)

**Unicode** attribue à chaque caractère de toutes les écritures humaines un identifiant unique appelé **point de code** (*code point*), noté `U+XXXX` (ex. `U+0041` pour `'A'`, `U+00E9` pour `'é'`, `U+20AC` pour `'€'`).

**UTF-8** encode chaque point de code Unicode sur **1 à 4 octets** selon un schéma auto-synchronisant :

| Plage de points de code | Octets | Motif binaire des octets UTF-8 | Exemple |
| :--- | :---: | :--- | :--- |
| `U+0000` – `U+007F` | 1 | `0xxxxxxx` | `'A'` (`U+0041`) → `0x41` (**100 % compatible ASCII**) |
| `U+0080` – `U+07FF` | 2 | `110xxxxx 10xxxxxx` | `'é'` (`U+00E9`) → `0xC3 0xA9` |
| `U+0800` – `U+FFFF` | 3 | `1110xxxx 10xxxxxx 10xxxxxx` | `'€'` (`U+20AC`) → `0xE2 0x82 0xAC` |
| `U+10000` – `U+10FFFF` | 4 | `11110xxx 10xxxxxx 10xxxxxx 10xxxxxx` | Émojis, symboles rares |

### Pourquoi UTF-8 s'intègre particulièrement bien avec le C

1. **Rétrocompatibilité ASCII totale** : tout texte ASCII pur est déjà de l'UTF-8 valide, octet pour octet.
2. **Jamais d'octet nul `0x00` au milieu d'un caractère multi-octets** : tous les octets d'une séquence multi-octets ont leur bit de poids fort à `1` (`>= 0x80`). Les chaînes C terminées par `'\0'` (`strlen`, `strcmp`, `strcpy`, `printf("%s")`) continuent donc de fonctionner sans couper prématurément les chaînes UTF-8.
3. **Indépendance vis-à-vis de l'*endianness*** : UTF-8 est un flux d'octets ordonné, contrairement à UTF-16 ou UTF-32.

En revanche, **un indice `str[i]` et la fonction `strlen(str)` travaillent toujours en octets**, jamais en points de code Unicode ni en graphèmes visibles.

---

## 3. Pratique / Code

Le programme [`exercises/ascii_and_utf8_bytes.c`](exercises/ascii_and_utf8_bytes.c) affiche les valeurs numériques et binaires de plusieurs caractères ASCII, compare la conversion majuscule → minuscule par arithmétique ASCII vs `tolower()`, puis inspecte les octets UTF-8 bruts de `"A"`, `"é"`, `"€"` et `"Café"`.

```c
/* Remarquer le cast (unsigned char) obligatoire avant l'appel a tolower() */
char lower_ctype = (char)tolower((unsigned char)upper);

/* En C17, on peut aussi inspecter explicitement les octets UTF-8 : */
inspect_utf8_string("Cafe", "Caf\xC3\xA9", 4u); /* 4 points de code, 5 octets */
```

Compilation et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g \
  "courses/part_01_cs_and_c_environment/ch02_hardware_and_data_representation/05_character_encoding_ascii_utf8/exercises/ascii_and_utf8_bytes.c" \
  -o ascii_and_utf8_bytes && ./ascii_and_utf8_bytes
```

Sortie réelle vérifiée :

```text
=== Codes ASCII ===
'0' -> dec =  48 | hex = 0x30 | bin = 00110000
'9' -> dec =  57 | hex = 0x39 | bin = 00111001
'A' -> dec =  65 | hex = 0x41 | bin = 01000001
'Z' -> dec =  90 | hex = 0x5A | bin = 01011010
'a' -> dec =  97 | hex = 0x61 | bin = 01100001
'z' -> dec = 122 | hex = 0x7A | bin = 01111010
' ' -> dec =  32 | hex = 0x20 | bin = 00100000

=== Conversion majuscule <-> minuscule (ASCII) ===
'G' (0x47) -> decalage +32 : 'g' (0x67) | tolower : 'g' (0x67)

=== Inspection des octets UTF-8 ===
A (ASCII)  | 1 point(s) de code | strlen = 1 octet(s) | octets : 0x41 (01000001)
e aigu     | 1 point(s) de code | strlen = 2 octet(s) | octets : 0xC3 (11000011) 0xA9 (10101001)
euro       | 1 point(s) de code | strlen = 3 octet(s) | octets : 0xE2 (11100010) 0x82 (10000010) 0xAC (10101100)
Cafe       | 4 point(s) de code | strlen = 5 octet(s) | octets : 0x43 (01000011) 0x61 (01100001) 0x66 (01100110) 0xC3 (11000011) 0xA9 (10101001)
```

Observez les bits de tête des octets UTF-8 :
- `'é'` commence par `11000011` (`110...` = début d'une séquence de 2 octets) suivi de `10101001` (`10...` = octet de continuation).
- `'€'` commence par `11100010` (`1110...` = début d'une séquence de 3 octets) suivi de deux octets `10...`.

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Passer directement un `char` signé à `tolower(c)` ou `isalpha(c)`** | Sur les plateformes où `char` est signé (x86-64 Linux/macOS), un octet UTF-8 comme `0xC3` devient négatif (`-61`), ce qui provoque un **Undefined Behavior** dans `<ctype.h>`. | Toujours convertir explicitement en `(unsigned char)` : `tolower((unsigned char)c)`. |
| **Tronquer une chaîne UTF-8 à un indice d'octet arbitraire** | Couper `"Café"` après 4 octets laisse `0xC3` orphelin sans `0xA9`, produisant de l'UTF-8 invalide. | Distinguer taille en octets (`strlen`, buffers) et comptage de points de code ; utiliser une fonction UTF-8 dédiée ou une bibliothèque (ex. ICU, `utf8proc`) pour manipuler du texte international. |
| **Confondre `'0'` (caractère, valeur `48`) et `0` / `'\0'` (entier nul)** | Écrire `str[i] = '0'` au lieu de `str[i] = '\0'` ne termine pas la chaîne C, provoquant une lecture hors bornes par `printf`/`strlen`. | Utiliser `'\0'` pour le terminateur nul d'une chaîne, `'0'` uniquement pour le caractère chiffre zéro. |

---

## 5. Vérification

### Questions de compréhension

1. Quelle est la valeur numérique (décimale et hexadécimale) des caractères ASCII `'0'`, `'A'` et `'a'` ?
2. Pourquoi `strlen("Café")` renvoie-t-il `5` en UTF-8 alors que le mot comporte 4 lettres ?
3. Pourquoi doit-on écrire `isalpha((unsigned char)c)` plutôt que `isalpha(c)` lorsque `c` est de type `char` ?

### Mini-exercice pratique

Modifie [`exercises/ascii_and_utf8_bytes.c`](exercises/ascii_and_utf8_bytes.c) pour :
1. Écrire une petite fonction `size_t count_utf8_codepoints(const char *s)` qui parcourt les octets jusqu'à `'\0'` et incrémente le compteur uniquement lorsque `((unsigned char)s[i] & 0xC0u) != 0x80u` (c'est-à-dire tout octet qui n'est pas un octet de continuation `10xxxxxx`).
2. Vérifier que cette fonction renvoie `4` pour `"Caf\xC3\xA9"` alors que `strlen` renvoie `5`.

---

## 6. À retenir

- En C, `char` est un entier de **1 octet** ; l'encodage **ASCII** mappe les codes `0..127` sur 1 octet.
- **UTF-8** encode tout Unicode sur **1 à 4 octets**, reste 100 % compatible avec ASCII et n'introduit jamais d'octet nul `0x00` dans une séquence multi-octets.
- En C, `strlen()` et `s[i]` opèrent toujours sur des **octets**, jamais directement sur des caractères Unicode.
- Avec les fonctions de `<ctype.h>` (`isalpha`, `tolower`, `isdigit`...), toujours convertir l'argument `char` en `(unsigned char)` pour éviter tout *Undefined Behavior*.

---

## Références

- RFC 3629 — *UTF-8, a transformation format of ISO 10646*.
- ISO/IEC 9899:2018 (C17) — Section 5.2.1 (*Character sets*) et Section 7.4 (`<ctype.h>`).
- SEI CERT C Coding Standard — Règle `STR37-C` (*Arguments to character-handling functions must be representable as an unsigned char*).
- `cppreference.com` (section C) — `<ctype.h>` et types de caractères.
