# 2.7. Organisation mémoire d'un processus (text, data, BSS, heap, stack)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.7. Organisation mémoire d'un processus (text, data, BSS, heap, stack)` (`sources/table_of_contents.md`)

---

## 1. Intuition

Lorsqu'un programme C est exécuté, le système d'exploitation lui attribue un **espace d'adressage virtuel** propre, isolé des autres processus. Toutes les variables et fonctions d'un programme ne vivent pas au même endroit : une constante littérale ne peut pas être modifiée, une variable locale disparaît dès la fin de sa fonction, tandis qu'un bloc alloué par `malloc` persiste jusqu'à l'appel explicite à `free`.

Connaître les **segments mémoire d'un processus** (`text`, `rodata`, `data`, `BSS`, `heap`, `stack`) est le socle mental qui rend immédiatement compréhensibles les erreurs de segmentation (*segmentation fault*), les dépassements de pile (*stack overflow*), les fuites mémoire et la portée/durée de vie des variables en C.

---

## 2. Explication structurée

### Cartographie typique de l'espace d'adressage virtuel (64 bits Unix/Linux/macOS)

```text
Adresses hautes (ex. 0x7ff7...)
+---------------------------------------------------------+
|  STACK (Pile d'appels)                                  |  Variables locales, paramètres,
|       |   (croît vers les adresses basses)              |  adresses de retour des fonctions.
|       v                                                 |  Gestion automatique (LIFO).
|                                                         |
|  [ Bibliothèques dynamiques partagées, mmap ]           |  libc / libSystem, fichiers mappés.
|                                                         |
|       ^                                                 |
|       |   (croît vers les adresses hautes / zones mmap) |
|  HEAP (Tas)                                             |  Allocation dynamique (malloc/calloc/
+---------------------------------------------------------+  realloc/free). Durée de vie manuelle.
|  BSS (Block Started by Symbol)                          |  Globales et static non initialisées
+---------------------------------------------------------+  (mises à zéro par l'OS au démarrage).
|  DATA (Données initialisées)                            |  Globales et static initialisées != 0.
+---------------------------------------------------------+
|  RODATA (Données en lecture seule)                      |  Chaînes littérales, constantes const.
+---------------------------------------------------------+
|  TEXT (Code exécutable)                                 |  Instructions machine des fonctions
+---------------------------------------------------------+  (lecture + exécution, non modifiable).
Adresses basses (ex. 0x1000...)
```

*(Note : la disposition exacte est randomisée à chaque exécution par **ASLR** — Address Space Layout Randomization — pour des raisons de sécurité, et macOS/Linux placent certaines zones d'allocation `malloc` dans des régions virtuelles distinctes, mais la séparation logique des segments reste identique.)*

### Rôle, durée de vie et permissions de chaque segment

| Segment | Contenu C typique | Permissions mémoire | Durée de vie |
| :--- | :--- | :--- | :--- |
| **`text`** | Instructions machine compilées (`main`, fonctions). | Lecture + Exécution (`R-X`) | Toute la durée du processus. |
| **`rodata`** | Chaînes littérales (`"hello"`), constantes globales `const`. | Lecture seule (`R--`) | Toute la durée du processus. |
| **`data`** | Variables globales et `static` initialisées à une valeur non nulle (`int g = 42;`). | Lecture + Écriture (`RW-`) | Toute la durée du processus. |
| **`BSS`** | Variables globales et `static` sans initialiseur explicite ou initialisées à `0`. | Lecture + Écriture (`RW-`) | Toute la durée du processus (n'occupe pas de place dans le fichier binaire sur disque, initialisé à 0 au chargement). |
| **`heap`** | Mémoire obtenue via `malloc`, `calloc`, `realloc`. | Lecture + Écriture (`RW-`) | De l'allocation jusqu'au `free()` (ou fin du processus). |
| **`stack`** | Variables locales automatiques, paramètres, *stack frames* d'appels de fonctions. | Lecture + Écriture (`RW-`) | De l'entrée dans le bloc/fonction jusqu'à sa sortie. |

### Lien direct avec les erreurs classiques

- **Écrire dans `rodata` ou `text`** (ex. modifier une chaîne littérale `char *s = "abc"; s[0] = 'X';`) → violation de permission matérielle (MMU) → signal **`SIGSEGV`** (*Segmentation fault*).
- **Récursion infinie ou tableau local de plusieurs Mo sur la pile** (`int buf[4000000];`) → dépassement de la limite de pile (souvent 8 Mio sous Linux/macOS) → ***stack overflow*** (`SIGSEGV`).
- **Oublier `free()` sur le tas** → le segment `heap` grossit indéfiniment (**fuite mémoire**).

---

## 3. Pratique / Code

Le programme [`exercises/memory_segments_demo.c`](exercises/memory_segments_demo.c) affiche les adresses virtuelles réelles de variables placées dans chaque segment (`text`, `rodata`, `data`, `BSS`, `heap`, `stack`) et vérifie la direction de croissance de la pile lors d'un appel de fonction imbriqué.

Note technique ISO C strict (`-Wpedantic`) : la norme n'autorise pas la conversion directe d'un pointeur de fonction en `void *`. Le programme inspecte donc les octets du pointeur de fonction via `memcpy`, et convertit deux adresses de pile en `uintptr_t` pour les comparer sans comportement indéfini.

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

Sortie réelle vérifiée (macOS x86_64 ; adresses différentes à chaque lancement à cause de l'ASLR) :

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

Observations directes sur les adresses :
- `text` (`0x101e2a958`) < `rodata` (`0x101e2acf0`) < `data` (`0x101e2c020`) < `BSS` (`0x101e2c0a0`) sont regroupés dans les adresses basses du binaire chargé.
- `heap` (`0x600001808050`) se situe dans une région dédiée aux allocations dynamiques.
- `stack` (`0x7ff7be0d3a58`) se trouve tout en haut de l'espace d'adressage utilisateur, et la variable locale de la fonction appelée (`0x7ff7be0d3a24`) est à une adresse **plus basse** (`-0x34` octets) : la pile croît vers les adresses décroissantes.

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Retourner l'adresse d'une variable locale (`return &x;`)** | Dès que la fonction retourne, son *stack frame* est détruit : le pointeur devient un *dangling pointer* (UB dès son déréférencement). | Retourner la valeur par copie, passer un pointeur de sortie depuis l'appelant, ou allouer sur le tas (`malloc`) avec un contrat clair de `free`. |
| **Allouer de très gros tableaux sur la pile** | La pile a une taille limitée (souvent 8 Mio sous Unix, 1 Mio par défaut sous Windows) : un gros tableau local provoque un *stack overflow* brutal. | Placer les gros tampons sur le tas (`malloc`) ou en stockage statique si leur taille est fixe et maîtrisée. |
| **Oublier qu'une variable locale non initialisée contient des octets indéterminés** | Contrairement aux variables globales/statiques (segment `BSS`, toujours à `0`), la pile n'est **pas** remise à zéro entre deux appels de fonction. | Toujours initialiser explicitement chaque variable locale lors de sa déclaration (`int count = 0;`). |

---

## 5. Vérification

### Questions de compréhension

1. Quelle est la différence entre le segment **`data`** et le segment **`BSS`** ? Pourquoi le segment `BSS` réduit-il la taille du fichier binaire sur disque ?
2. Pourquoi la tentative de modification d'une chaîne littérale placée dans `rodata` provoque-t-elle un `SIGSEGV` ?
3. Quelle différence existe-t-il entre la gestion de la durée de vie sur la **`stack`** et sur le **`heap`** ?

### Mini-exercice pratique

Modifie [`exercises/memory_segments_demo.c`](exercises/memory_segments_demo.c) pour :
1. Ajouter une variable `static int local_static = 7;` dans `main` et afficher son adresse : dans quel segment se trouve-t-elle (proche de `data` ou de `stack`) ?
2. Allouer un second bloc `int *heap_value_2 = malloc(sizeof *heap_value_2);`, afficher son adresse (et vérifier qu'il est proche de `heap_value`), puis libérer les deux blocs avec `free`.
3. Exécuter le programme deux fois de suite pour observer l'effet de l'ASLR sur les adresses affichées.

---

## 6. À retenir

- Un processus C dispose d'un espace d'adressage virtuel découpé en segments aux rôles et permissions distincts : **`text`**, **`rodata`**, **`data`**, **`BSS`**, **`heap`** et **`stack`**.
- Les variables globales et `static` vivent toute la durée du programme (`data`/`BSS`) et sont initialisées à zéro par défaut.
- Les variables locales vivent sur la **`stack`** (gestion automatique, taille limitée, non initialisées par défaut).
- Les allocations `malloc`/`calloc`/`realloc` vivent sur le **`heap`** (taille flexible, libération manuelle obligatoire via `free`).

---

## Références

- Michael Kerrisk, *The Linux Programming Interface* (No Starch Press) — Chapitre 6 (« Processes », section 6.3 « Memory Layout of a Process »).
- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Chapitres 7 et 9.
- ISO/IEC 9899:2018 (C17) — Section 6.2.4 (*Storage durations of objects*).
- Page `man size` (inspection des tailles des segments `text`, `data`, `bss` d'un binaire compilé).
