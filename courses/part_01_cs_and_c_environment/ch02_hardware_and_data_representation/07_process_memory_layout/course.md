# 2.7. Organisation mémoire d'un processus (text, data, BSS, heap, stack)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.7. Organisation mémoire d'un processus (text, data, BSS, heap, stack)` (`sources/table_of_contents.md`)

---

## 1. Intuition

Lorsqu'un programme C est lancé par le système d'exploitation, ce dernier lui attribue son propre **espace d'adressage virtuel** isolé des autres processus. Toutes les données du programme n'y sont pas stockées au même endroit ni avec les mêmes permissions : le code machine ne doit pas être modifié, une variable locale disparaît dès le retour de sa fonction, tandis qu'un bloc alloué par `malloc` survit jusqu'à son `free`.

Connaître les **segments mémoire** (`text`, `rodata`, `data`, `BSS`, `heap`, `stack`) permet de comprendre instantanément la durée de vie des variables, la cause d'un *segmentation fault* (ex. écrire dans `rodata`), un *stack overflow* ou une fuite mémoire sur le tas.

---

## 2. Explication structurée

### Carte typique de l'espace d'adressage virtuel d'un processus (Linux / macOS 64 bits)

```text
Adresses hautes
+-------------------------------------------------------------+
|  Espace noyau (non accessible directement en user space)    |
+-------------------------------------------------------------+
|  Stack (pile)   : variables locales, paramètres, adresses   |
|        |          de retour de fonctions (croît vers le bas)|
|        v                                                    |
|                     (zone libre)                            |
|        ^                                                    |
|        |                                                    |
|  Heap (tas)     : allocations dynamiques (malloc / free)    |
+-------------------------------------------------------------+
|  BSS            : globales & static non initialisées (= 0)  |
+-------------------------------------------------------------+
|  Data           : globales & static initialisées (!= 0)     |
+-------------------------------------------------------------+
|  Rodata         : constantes, littéraux de chaînes ("abc")  |
+-------------------------------------------------------------+
|  Text (code)    : instructions machine (lecture + exec)     |
+-------------------------------------------------------------+
Adresses basses
```

> Note : sur les systèmes modernes (macOS, Linux), l'**ASLR** (*Address Space Layout Randomization*) déplace aléatoirement la base des segments à chaque exécution pour compliquer l'exploitation de failles mémoire. De plus, les allocateurs modernes (notamment `malloc` sur macOS ou pour de gros blocs via `mmap`) peuvent placer les allocations du tas dans des plages virtuelles distinctes.

### Caractéristiques des segments

| Segment | Contenu en C | Permissions typiques | Durée de vie |
| :--- | :--- | :---: | :--- |
| **`text`** | Instructions machine compilées des fonctions (`main`, etc.). | Lecture + Exécution (`r-x`) | Toute la durée du processus. |
| **`rodata`** | Littéraux de chaînes (`"texte"`), globales `const`. | Lecture seule (`r--`) | Toute la durée du processus. |
| **`data`** | Variables globales ou `static` initialisées à une valeur non nulle (`int g = 42;`). | Lecture + Écriture (`rw-`) | Toute la durée du processus. |
| **`BSS`** | Variables globales ou `static` non explicitement initialisées (ou initialisées à `0`) : garanties mises à **zéro** au chargement, sans occuper d'espace dans le fichier exécutable sur disque. | Lecture + Écriture (`rw-`) | Toute la durée du processus. |
| **`heap` (tas)** | Blocs alloués dynamiquement (`malloc`, `calloc`, `realloc`). | Lecture + Écriture (`rw-`) | De l'allocation jusqu'à `free()` (ou fin du processus). |
| **`stack` (pile)** | Cadres d'appels (*stack frames*), variables locales automatiques et paramètres. | Lecture + Écriture (`rw-`) | Entrée dans le bloc/fonction → sortie du bloc/fonction. |

---

## 3. Pratique / Code

Le programme [`exercises/memory_segments_demo.c`](exercises/memory_segments_demo.c) place une donnée dans chaque zone (`text`, `rodata`, `data`, `BSS`, `heap`, `stack`), affiche leurs adresses virtuelles respectives, puis appelle une seconde fonction `inspect_nested_stack` pour observer le sens de croissance de la pile.

Note de conformité C17 (`-Wpedantic`) : la norme ISO C n'autorise pas de convertir directement un pointeur de fonction en `void *` pour `%p`. Le programme copie donc les octets du pointeur de fonction via `memcpy` afin de rester strictement conforme.

Extrait clé :

```c
static const char g_rodata_text[] = "constante en lecture seule";
static int g_data_initialized = 42;
static int g_bss_uninitialized; /* garanti initialise a 0 */
```

Compilation et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g \
   "courses/part_01_cs_and_c_environment/ch02_hardware_and_data_representation/07_process_memory_layout/exercises/memory_segments_demo.c" \
   -o memory_segments_demo && ./memory_segments_demo
```

Sortie réelle vérifiée (macOS x86_64 ; les adresses exactes changent à chaque lancement à cause de l'ASLR) :

```text
Segment text (octets bruts du pointeur de fonction) : 0x0000000101e2a958 (taille = 8 octets)
Segment rodata (tableau const global)              : 0x101e2acf0
Segment data   (globale initialisee = 42)          : 0x101e2c020
Segment BSS    (globale non initialisee = 0)       : 0x101e2c0a0
Segment heap   (bloc alloue par malloc = 300)      : 0x600001808050
Segment stack  (variable locale main = 100)        : 0x7ff7be0d3a58
Segment stack  (variable locale fonction appelee)  : 0x7ff7be0d3a24
Direction observee de la pile : adresses decroissantes
```

Observations directes :
- Les segments de l'exécutable (`text` → `rodata` → `data` → `BSS`) se suivent aux adresses basses (`0x101e2...`).
- La variable globale `g_bss_uninitialized` vaut bien `0` automatiquement (contrairement à une variable locale non initialisée sur la pile).
- La variable locale de la fonction appelée (`0x7ff7be0d3a24`) a une adresse inférieure à celle de `main` (`0x7ff7be0d3a58`) : sur `x86_64` (et `arm64`), la pile croît vers les adresses décroissantes.

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Tenter de modifier un littéral de chaîne (`char *s = "abc"; s[0] = 'X';`)** | Le littéral réside en `rodata` (lecture seule) : écrire dedans est un **UB** qui déclenche un *segmentation fault* immédiat. | Déclarer les pointeurs sur littéraux en `const char *s = "abc";`, ou copier dans un tableau modifiable `char s[] = "abc";`. |
| **Retourner l'adresse d'une variable locale (`return &local;`)** | Dès le retour de la fonction, son cadre de pile est détruit : le pointeur devient pendant (*dangling pointer*) → **UB**. | Retourner par valeur, écrire dans un tampon fourni par l'appelant, ou allouer sur le tas (`malloc`) avec un contrat clair de libération. |
| **Croire qu'une variable locale sur la pile est initialisée à `0` comme en `BSS`** | Une variable locale non initialisée contient une valeur indéterminée ; la lire est un **UB**. | Toujours initialiser explicitement chaque variable locale lors de sa déclaration (`int x = 0;`). |
| **Comparer directement deux pointeurs vers des objets indépendants avec `<`** | En ISO C, `<` entre pointeurs n'est défini que s'ils pointent dans le même tableau/objet. | Convertir en `uintptr_t` (`<stdint.h>`) si l'on veut uniquement comparer les valeurs numériques d'adresses à des fins de diagnostic. |

---

## 5. Vérification

### Questions de compréhension

1. Quelle différence distingue le segment `data` du segment `BSS`, et pourquoi cette séparation réduit-elle la taille du fichier exécutable sur disque ?
2. Pourquoi la variable locale d'une fonction appelée a-t-elle généralement une adresse plus petite que celle de `main` sur `x86_64` ?
3. Dans quel segment mémoire se trouve chacune des entités suivantes : (a) le code de `main`, (b) `"hello"`, (c) `static int counter;` (sans valeur initiale), (d) un tableau retourné par `malloc(1024)`, (e) `int i = 0;` dans `main` ?

### Mini-exercice pratique

1. Lancez [`exercises/memory_segments_demo.c`](exercises/memory_segments_demo.c) deux fois de suite : vérifiez que les adresses affichées changent à chaque exécution (effet de l'ASLR).
2. Inspectez les sections du binaire compilé avec `size ./memory_segments_demo` (macOS et Linux) et repérez les tailles des segments de code (`__TEXT`/`text`) et de données (`__DATA`/`data`/`bss`).

---

## 6. À retenir

- Un processus C s'exécute dans un espace d'adressage virtuel structuré en segments aux permissions et durées de vie distinctes : **`text`**, **`rodata`**, **`data`**, **`BSS`**, **`heap`** et **`stack`**.
- Les variables globales/statiques non initialisées résident dans **`BSS`** et sont garanties à `0` ; les variables locales sur la **`stack`** ne sont **jamais** initialisées automatiquement.
- La **`stack`** gère les appels de fonctions rapidement mais avec une taille limitée ; le **`heap`** (`malloc`/`free`) gère les données de taille dynamique ou survivant à l'appel de fonction.
- Respecter les permissions et la durée de vie de chaque segment évite la majorité des *segmentation faults* et des *dangling pointers*.

---

## Références

- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Chapitre 9 (*Virtual Memory*).
- Michael Kerrisk, *The Linux Programming Interface* — Section 6.3 (*Memory Layout of a Process*).
- ISO/IEC 9899:2018 (C17) — Section 6.2.4 (*Storage durations of objects*) et 6.7.9 (*Initialization*).
