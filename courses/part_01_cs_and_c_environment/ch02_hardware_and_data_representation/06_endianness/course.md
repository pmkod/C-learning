# 2.6. Ordre des octets (*endianness* : little-endian vs big-endian)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.6. Ordre des octets (endianness : little-endian vs big-endian)` (`sources/table_of_contents.md`)

---

## 1. Intuition

Un entier sur 1 octet (`uint8_t`) n'occupe qu'une seule case mémoire : son stockage est sans ambiguïté. En revanche, un entier sur 4 octets comme `0x12345678` occupe **4 adresses consécutives** (`A`, `A+1`, `A+2`, `A+3`). Quel octet le processeur place-t-il à l'adresse la plus basse `A` : l'octet de poids fort (`0x12`) ou l'octet de poids faible (`0x78`) ?

Cette convention s'appelle l'**ordre des octets** (*endianness*). Elle est invisible tant que vos données restent dans le même programme en mémoire, mais devient critique dès que vous inspectez la mémoire brute, lisez/écrivez un **fichier binaire** (PNG, ELF, SQLite) ou échangez des paquets sur le **réseau** (TCP/IP).

---

## 2. Explication structurée

### Little-endian vs Big-endian pour `uint32_t x = 0x12345678u`

Dans `0x12345678` :
- **`0x12`** est l'octet de poids fort (*MSB — Most Significant Byte*).
- **`0x78`** est l'octet de poids faible (*LSB — Least Significant Byte*).

| Convention | Adresse `A+0` | Adresse `A+1` | Adresse `A+2` | Adresse `A+3` | Architectures / protocoles typiques |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Big-endian** (poids fort en premier) | `0x12` | `0x34` | `0x56` | `0x78` | Protocoles réseau TCP/IP (*network byte order*), PNG, Java bytecode, SPARC, anciens PowerPC/MIPS. |
| **Little-endian** (poids faible en premier) | `0x78` | `0x56` | `0x34` | `0x12` | `x86` / `x86_64`, `ARM64` (macOS Apple Silicon, majorité Linux/Android/Windows), `RISC-V`, formats x86 ELF/PE, fichiers WAV/ZIP. |

### Ce que l'endianness n'affecte PAS

Point crucial souvent mal compris :
- L'endianness concerne l'**ordre des octets en mémoire**, **pas** les opérateurs arithmétiques ou de décalage en C.
- Quelle que soit la machine (little-endian ou big-endian), `0x12345678u >> 24` vaut **toujours** `0x12u` et `0x12345678u & 0xFFu` vaut **toujours** `0x78u`.
- Les tableaux d'octets et les chaînes `char[]` (`"ABCD"`) sont toujours stockés dans l'ordre des indices (`'A'` à `A+0`, `'B'` à `A+1`, `'C'` à `A+2`, `'D'` à `A+3`).

### Comment écrire du code de sérialisation indépendant de l'architecture

Grâce au fait que les décalages de bits (`>>`, `<<`) opèrent toujours sur la **valeur logique** de l'entier (et non sur l'ordre physique en mémoire), on peut sérialiser et désérialiser un entier en big-endian (ou little-endian) de façon **100 % portable** :

```c
/* Toujours big-endian, que le CPU hote soit little-endian ou big-endian */
out[0] = (uint8_t)((value >> 24) & 0xFFu);
out[1] = (uint8_t)((value >> 16) & 0xFFu);
out[2] = (uint8_t)((value >> 8) & 0xFFu);
out[3] = (uint8_t)(value & 0xFFu);
```

En programmation réseau POSIX (`<arpa/inet.h>`, Partie 9), les fonctions `htons`/`htonl` (*host to network short/long*) et `ntohs`/`ntohl` convertissent entre l'ordre hôte et l'ordre réseau (big-endian).

---

## 3. Pratique / Code

Le programme [`exercises/detect_endianness.c`](exercises/detect_endianness.c) copie les octets d'un `uint32_t` valant `0x12345678u` dans un tableau `unsigned char[4]` via `memcpy`, affiche chaque octet par adresse croissante, identifie l'endianness de la machine, puis illustre une sérialisation/désérialisation portable en big-endian.

Extrait clé :

```c
const uint32_t sample = 0x12345678u;
unsigned char raw[sizeof sample];
memcpy(raw, &sample, sizeof sample);
```

Compilation et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g \
   "courses/part_01_cs_and_c_environment/ch02_hardware_and_data_representation/06_endianness/exercises/detect_endianness.c" \
   -o detect_endianness && ./detect_endianness
```

Sortie réelle vérifiée (macOS x86_64) :

```text
Valeur logique : 0x12345678
Octets en memoire (adresses croissantes) :
  offset +0 : 0x78
  offset +1 : 0x56
  offset +2 : 0x34
  offset +3 : 0x12
Architecture detectee : little-endian (octet de poids faible en premier)

Serialisation portable en big-endian (ordre reseau) :
  wire[0..3] = 12 34 56 78
Deserialisation portable : 0x12345678 (identique)
```

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Écrire un `uint32_t` ou une `struct` directement dans un fichier ou socket avec `fwrite(&x, sizeof x, 1, f)`** | Le fichier généré dépend de l'endianness (et du padding) de la machine émettrice et devient illisible sur une architecture différente. | Définir explicitement l'endianness du format (souvent big-endian pour le réseau, little-endian pour certains formats disque) et sérialiser octet par octet par décalages. |
| **Oublier de convertir en `uint32_t` avant un décalage à gauche dans `read_u32_be`** | En C, `in[0] << 24` sur un `uint8_t` est promu en **`int` signé** : si `in[0] >= 0x80`, décaler dans le bit de signe d'un `int` 32 bits est un **UB**. | Toujours convertir explicitement chaque octet en type cible non signé avant le décalage : `(uint32_t)in[0] << 24`. |
| **Transtyper un tampon d'octets directement en `*(uint32_t *)buf`** | Double risque : violation potentielle d'alignement (UB / crash sur certaines architectures) et dépendance à l'endianness hôte. | Lire et reconstruire les entiers depuis `const uint8_t *` via décalages ou `memcpy`. |

---

## 5. Vérification

### Questions de compréhension

1. Comment les 4 octets de `0xCAFEBABEu` sont-ils disposés aux adresses `A+0`, `A+1`, `A+2`, `A+3` sur une machine little-endian, puis sur une machine big-endian ?
2. Pourquoi la fonction `write_u32_be` fonctionne-t-elle sans `#ifdef` sur **toutes** les architectures, little-endian comme big-endian ?
3. Pourquoi doit-on écrire `((uint32_t)in[0] << 24)` plutôt que `(in[0] << 24)` dans `read_u32_be` ?

### Mini-exercice pratique

Ajoutez dans [`exercises/detect_endianness.c`](exercises/detect_endianness.c) deux fonctions `write_u32_le` et `read_u32_le` (format little-endian explicite), puis vérifiez que `write_u32_le` produit `78 56 34 12` pour `0x12345678u` et que `read_u32_le` reconstruit `0x12345678u`.

---

## 6. À retenir

- L'**endianness** définit l'ordre de stockage en mémoire des octets d'une donnée multi-octets : **little-endian** (octet de poids faible à l'adresse la plus basse) ou **big-endian** (octet de poids fort en premier).
- Les CPU grand public actuels (`x86_64`, `ARM64` courant) sont majoritairement **little-endian**, tandis que les protocoles réseau TCP/IP imposent le **big-endian** (*network byte order*).
- Les opérations bit à bit (`<<`, `>>`, `&`) travaillent toujours sur la valeur logique et permettent d'écrire une sérialisation/désérialisation **100 % portable**.

---

## Références

- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Section 2.1.3 (*Addressing and Byte Ordering*).
- Rob Pike (2012), *The Byte Order Fallacy* (commandcenter.blogspot.com).
- ISO/IEC 9899:2018 (C17) — Section 6.2.6 (*Representations of types*).
