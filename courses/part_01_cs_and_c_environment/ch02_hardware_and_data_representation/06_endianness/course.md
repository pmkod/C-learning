# 2.6. Ordre des octets (*endianness* : little-endian vs big-endian)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.6. Ordre des octets (endianness : little-endian vs big-endian)` (`sources/table_of_contents.md`)

---

## 1. Intuition

Un `uint8_t` (1 octet) n'a qu'une seule façon d'être rangé en mémoire. Mais dès qu'une donnée s'étend sur plusieurs octets — un `uint16_t` (2 octets), un `uint32_t` (4 octets) ou un `uint64_t` (8 octets) — le processeur doit choisir dans quel ordre placer ces octets aux adresses mémoire croissantes : **l'octet de poids fort en premier** (*big-endian*) ou **l'octet de poids faible en premier** (*little-endian*).

Cette différence n'a aucun impact tant que vous manipulez vos entiers dans un même programme sur une même machine. En revanche, dès que vous **lisez un fichier binaire** (PNG, WAV, ELF), **communiquez sur le réseau** (TCP/IP) ou **inspectez de la mémoire brute** dans un débogueur, ignorer l'*endianness* inverse complètement les valeurs numériques.

---

## 2. Explication structurée

### Little-endian vs Big-endian sur l'entier `0x12345678`

Dans le nombre hexadécimal `0x12345678` :
- `0x12` est l'**octet de poids fort** (*MSB — Most Significant Byte*).
- `0x78` est l'**octet de poids faible** (*LSB — Least Significant Byte*).

Voici comment ces 4 octets sont disposés à partir d'une adresse de base `0x1000` :

```text
Adresse mémoire :   0x1000   0x1001   0x1002   0x1003

Big-endian      :  [ 0x12 ] [ 0x34 ] [ 0x56 ] [ 0x78 ]   (MSB en premier — ordre réseau)
Little-endian   :  [ 0x78 ] [ 0x56 ] [ 0x34 ] [ 0x12 ]   (LSB en premier — x86-64, ARM64 moderne)
```

| Convention | Principe | Où la rencontre-t-on ? |
| :--- | :--- | :--- |
| **Little-endian** | L'octet de poids faible (`LSB`) est stocké à l'adresse la plus basse. | Processeurs x86, x86-64 (Intel/AMD), ARM64 (Apple Silicon, Linux ARM64, smartphones), RISC-V (mode standard). |
| **Big-endian** | L'octet de poids fort (`MSB`) est stocké à l'adresse la plus basse. | **Ordre réseau** (*network byte order* : IP, TCP, UDP, DNS), formats binaires comme PNG et JPEG, certains équipements réseau/mainframes (IBM z/Architecture, anciens PowerPC/SPARC). |

### Point crucial : l'*endianness* porte sur les octets, pas sur les opérations mathématiques

Les opérateurs C de décalage et de masque (`>>`, `<<`, `&`, `|`) travaillent toujours sur la **valeur mathématique** de l'entier, indépendamment de l'*endianness* matérielle !
- Sur une machine little-endian **et** sur une machine big-endian, `(0x12345678u >> 24) & 0xFFu` renvoie **toujours** `0x12`.
- C'est exactement ce qui permet d'écrire une **sérialisation et désérialisation 100 % portables** par décalages de bits, sans jamais avoir besoin de `#ifdef __LITTLE_ENDIAN__` dans le code métier.

---

## 3. Pratique / Code

Le programme [`exercises/detect_endianness.c`](exercises/detect_endianness.c) :
1. Copie les octets de `uint32_t sample = 0x12345678u` dans un tableau d'`unsigned char` via `memcpy` pour observer l'ordre mémoire de la machine hôte.
2. Implémente deux fonctions portables (`write_u32_be` et `read_u32_be`) qui encodent et décodent un entier 32 bits en **big-endian (ordre réseau)** quel que soit le processeur.

```c
static void write_u32_be(uint8_t out[4], uint32_t value) {
    out[0] = (uint8_t)((value >> 24) & 0xFFu);
    out[1] = (uint8_t)((value >> 16) & 0xFFu);
    out[2] = (uint8_t)((value >> 8) & 0xFFu);
    out[3] = (uint8_t)(value & 0xFFu);
}

static uint32_t read_u32_be(const uint8_t in[4]) {
    return ((uint32_t)in[0] << 24)
         | ((uint32_t)in[1] << 16)
         | ((uint32_t)in[2] << 8)
         | (uint32_t)in[3];
}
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

À noter : avec `-O2`, GCC et Clang reconnaissent le motif de `write_u32_be` / `read_u32_be` et génèrent directement une instruction CPU d'inversion d'octets (`bswap` sur x86-64, `rev` sur ARM64), combinant portabilité totale et performance maximale.

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Écrire un `int` ou une `struct` brut avec `fwrite(&x, sizeof x, 1, f)` pour un format échangé** | Le fichier dépend de l'*endianness*, de la taille des types et du *padding* de la machine d'origine. | Définir explicitement l'ordre d'octets du format (souvent big-endian ou little-endian documenté) et utiliser des fonctions `read_u32_be`/`write_u32_be` (ou `htons`/`htonl` en réseau POSIX). |
| **Croire que `>> 8` dépend de l'*endianness*** | Conduit à écrire du code conditionnel inutile et source de bugs. | Se souvenir que les décalages et masques opèrent sur les valeurs numériques, pas sur les adresses mémoire. |
| **Oublier de caster `in[0]` en `uint32_t` avant `<< 24`** | Un `uint8_t` promu en `int` signé puis décalé de 24 bits peut déborder dans le bit de signe (`>= 0x80 << 24`) → **Undefined Behavior** en C17. | Toujours convertir explicitement en `(uint32_t)in[0] << 24` avant de décaler. |

---

## 5. Vérification

### Questions de compréhension

1. Comment l'entier `uint16_t x = 0xCAFEu;` est-il stocké aux adresses `A` et `A + 1` sur une machine **little-endian** ? Et sur une machine **big-endian** ?
2. Pourquoi le réseau TCP/IP impose-t-il un ordre d'octets standard (*network byte order* = big-endian) ?
3. Pourquoi `write_u32_be` fonctionne-t-elle aussi bien sur un processeur little-endian que sur un processeur big-endian ?

### Mini-exercice pratique

Ajoute dans [`exercises/detect_endianness.c`](exercises/detect_endianness.c) deux fonctions `write_u32_le` et `read_u32_le` pour sérialiser/désérialiser en **little-endian** (format utilisé par exemple dans les fichiers WAV et ZIP), puis vérifie que `write_u32_le` produit `78 56 34 12` et que `read_u32_le` restitue `0x12345678`.

---

## 6. À retenir

- L'***endianness*** désigne l'ordre de stockage en mémoire des octets d'une valeur multi-octets : **little-endian** (LSB en premier, x86-64/ARM64) vs **big-endian** (MSB en premier, ordre réseau).
- Les opérations arithmétiques et bit à bit (`<<`, `>>`, `&`, `|`) opèrent sur les valeurs logiques et sont indépendantes de l'*endianness*.
- Pour la sérialisation binaire (fichiers, réseau), toujours encoder/décoder explicitement octet par octet avec des types `<stdint.h>` et des casts non signés avant décalage.

---

## Références

- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Section 2.1.3 (« Addressing and Byte Ordering »).
- Rob Pike (2012), *The Byte Order Fallacy* (sérialisation portable par décalages de bits).
- RFC 1700 / POSIX `<arpa/inet.h>` (`htons`, `htonl`, `ntohs`, `ntohl`).
