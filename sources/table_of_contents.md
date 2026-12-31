# SOMMAIRE COMPLET — FORMATION LANGAGE C ET PROGRAMMATION SYSTÈME

## PARTIE 1 — FONDAMENTAUX DE L'INFORMATIQUE ET ENVIRONNEMENT C

### Chapitre 1 : Introduction au langage C

1.1. Histoire, philosophie et place du langage C en informatique

1.2. Domaines d'application du C (systèmes d'exploitation, embarqué, réseaux, bases de données, compilateurs, calcul haute performance)

1.3. Standards du langage C (C89/C90, C99, C11, C17, C23) et choix d'un standard moderne

1.4. Langages compilés vs interprétés : du code source au binaire exécutable

1.5. La chaîne de compilation complète (préprocesseur, compilateur, assembleur, éditeur de liens)

1.6. Comportement défini, dépendant de l'implémentation, non spécifié et indéfini (*Undefined Behavior*)

### Chapitre 2 : Architecture matérielle et représentation des données

2.1. Fonctionnement d'un ordinateur : CPU, registres, mémoire vive (RAM), caches et bus

2.2. Représentation binaire, hexadécimale et octale

2.3. Entiers non signés, entiers signés (complément à deux) et dépassements (*overflow*)

2.4. Nombres à virgule flottante (norme IEEE 754, précision et erreurs d'arrondi)

2.5. Encodage des caractères (ASCII et aperçu d'UTF-8)

2.6. Ordre des octets (*endianness* : little-endian vs big-endian)

2.7. Organisation mémoire d'un processus (text, data, BSS, heap, stack)

### Chapitre 3 : Environnement de développement et outillage de base

3.1. Terminal Unix (Linux/macOS) et commandes essentielles pour le développeur C

3.2. Compilateurs C (`gcc` et `clang`) : installation, versions et invocation

3.3. Options de compilation essentielles (`-std=c17`, `-Wall`, `-Wextra`, `-Werror`, `-Wpedantic`, `-O0`/`-O2`, `-g`)

3.4. Configuration de l'éditeur (VS Code / éditeur terminal, `clangd`, `clang-format`)

3.5. Premier programme en C (`main`, `#include`, `printf`, code de retour)

3.6. Lire et interpréter les avertissements et erreurs du compilateur et de l'éditeur de liens

3.7. Git et GitHub pour un projet C (`.gitignore` adapté aux binaires et fichiers objets)

## PARTIE 2 — BASES DU LANGAGE C

### Chapitre 4 : Variables, types fondamentaux et opérateurs

4.1. Identifiants, déclarations, définitions, initialisation et commentaires

4.2. Types entiers fondamentaux (`char`, `short`, `int`, `long`, `long long`, `signed`/`unsigned`) et opérateur `sizeof`

4.3. Types entiers à largeur fixe (`<stdint.h>` : `int8_t`, `uint32_t`, `size_t`, `ptrdiff_t`) et limites (`<limits.h>`)

4.4. Types flottants (`float`, `double`, `long double`) et booléens (`<stdbool.h>`, `_Bool`/`bool`)

4.5. Constantes, littéraux, qualificateur `const` et modificateurs de type

4.6. Opérateurs arithmétiques, d'affectation, d'incrémentation et de décrémentation

4.7. Opérateurs de comparaison, opérateurs logiques et évaluation paresseuse (*short-circuit*)

4.8. Précédence, associativité et ordre d'évaluation des expressions

4.9. Conversions implicites (promotions entières, conversions arithmétiques usuelles) et conversions explicites (*cast*)

4.10. Opérateurs bit à bit (`&`, `|`, `^`, `~`, `<<`, `>>`) et masques binaires

### Chapitre 5 : Entrées/sorties standard et formatage

5.1. Flux standard (`stdin`, `stdout`, `stderr`) et mise en tampon (*buffering*)

5.2. Sortie formatée avec `printf`, `fprintf` et spécificateurs de format (`<inttypes.h>`)

5.3. Entrée sécurisée : limites de `scanf` et lecture fiable avec `fgets` + `strtol`/`strtod`

5.4. Entrées/sorties caractère par caractère (`getchar`, `putchar`, `EOF`)

5.5. Gestion du tampon d'entrée et validation rigoureuse des saisies

### Chapitre 6 : Structures de contrôle

6.1. Blocs, expressions, instructions et portée de bloc

6.2. Structures conditionnelles (`if`, `else if`, `else`) et opérateur ternaire `?:`

6.3. Instruction `switch`, `case`, `default` et gestion explicite du *fallthrough*

6.4. Boucles `while` et `do ... while`

6.5. Boucle `for` et idiomes de parcours avec `size_t`

6.6. Contrôle de flux (`break`, `continue`) et cas légitimes de `goto` en C (nettoyage de ressources)

### Chapitre 7 : Fonctions, portée et durée de vie

7.1. Déclaration (prototype), définition et appel de fonction

7.2. Passage par valeur et mécanisme de la pile d'appels (*call stack* et *stack frames*)

7.3. Valeur de retour, type `void` et conventions de codes d'erreur

7.4. Récursivité, pile d'appels et risque de débordement de pile (*stack overflow*)

7.5. Portée (*scope*), liaison (*linkage* : interne, externe, aucune) et classes de stockage (`auto`, `static`, `extern`, `register`)

7.6. Durée de vie des objets (automatique, statique, allouée, thread)

7.7. Fonctions `inline` et fonctions variadiques (`<stdarg.h>`)

7.8. Arguments de la ligne de commande (`int argc, char *argv[]`) et parsing d'options (`getopt`)

## PARTIE 3 — MÉMOIRE, POINTEURS, TABLEAUX ET CHAÎNES

### Chapitre 8 : Pointeurs en profondeur

8.1. Adresses mémoire, opérateur `&`, déréférencement `*` et représentation d'un pointeur

8.2. Pointeur nul (`NULL`), vérification systématique et déréférencement invalide (*segmentation fault*)

8.3. Passage par adresse pour modifier des variables et retourner plusieurs résultats

8.4. Pointeurs et `const` (`const T *`, `T * const`, `const T * const`)

8.5. Arithmétique des pointeurs et relation avec la taille du type pointé

8.6. Pointeur générique `void *` et conversion sécurisée

8.7. Pointeurs de pointeurs (`T **`) et cas d'usage concrets

8.8. Pointeurs de fonctions, callbacks et tables de dispatch

8.9. Qualificateur `restrict` et règle de *strict aliasing*

### Chapitre 9 : Tableaux et chaînes de caractères

9.1. Tableaux statiques à une dimension : disposition contiguë en mémoire et indexation

9.2. Dégradation tableau vers pointeur (*array decay*) et passage de tableaux aux fonctions

9.3. Tableaux multidimensionnels, disposition *row-major* et tableaux de pointeurs

9.4. Tableaux à longueur variable (VLA) : fonctionnement, limites et risques sur la pile

9.5. Chaînes de caractères en C : tableaux de `char` terminés par `'\0'` et littéraux en lecture seule

9.6. Bibliothèque `<string.h>` : `strlen`, `strcmp`, `strncmp`, `strchr`, `strstr`, `memcpy`, `memmove`, `memset`

9.7. Opérations sécurisées sur les chaînes : `snprintf`, risques de `strcpy`/`strcat`/`gets` et prévention des débordements de tampon

9.8. Manipulation de caractères (`<ctype.h>`) et piège du `char` signé

### Chapitre 10 : Allocation dynamique et gestion manuelle de la mémoire

10.1. Pile (*stack*) vs tas (*heap*) : fonctionnement, performances et cas d'usage

10.2. `malloc`, `calloc` et vérification obligatoire des échecs d'allocation

10.3. `realloc` : redimensionnement sécurisé (patron du pointeur temporaire) et tableaux dynamiques

10.4. `free`, propriété de la mémoire (*ownership*) et mise à `NULL`

10.5. Bugs mémoire classiques : fuites (*memory leaks*), *use-after-free*, *double free*, lectures/écritures hors limites

10.6. Allocation de structures complexes et de matrices 2D dynamiques (contiguës vs tableaux de pointeurs)

10.7. Stratégies d'allocation personnalisées : *arena allocator*, *pool allocator* et *bump allocator*

## PARTIE 4 — TYPES COMPOSITES, PRÉPROCESSEUR ET ORGANISATION MODULAIRE

### Chapitre 11 : Structures, unions et énumérations

11.1. Structures (`struct`) : définition, initialisation désignée (`.champ = valeur`) et accès (`.` et `->`)

11.2. Alignement mémoire, remplissage (*padding*), `offsetof`, `_Alignof`/`alignof` et optimisation de l'empreinte mémoire

11.3. Passage de structures par valeur vs par pointeur (`const struct *`)

11.4. Structures imbriquées, auto-référencées et membre de tableau flexible (*flexible array member*)

11.5. `typedef` : lisibilité, conventions et pièges avec les pointeurs

11.6. Unions (`union`), unions étiquetées (*tagged unions*) et réinterprétation mémoire (`memcpy` vs *type punning*)

11.7. Champs de bits (*bit-fields*) : usages bas niveau et limites de portabilité

11.8. Énumérations (`enum`) et constantes typées

### Chapitre 12 : Préprocesseur C

12.1. Rôle du préprocesseur et inspection du code prétraité (`-E`)

12.2. Directives `#include` (`<...>` vs `"..."`) et chemins de recherche (`-I`)

12.3. Macros objets (`#define`) vs `const` et `enum`

12.4. Macros fonctions : pièges des parenthèses, double évaluation et idiome `do { ... } while (0)`

12.5. Opérateurs de préprocesseur (`#`, `##`), macros variadiques (`__VA_ARGS__`) et macros prédéfinies (`__FILE__`, `__LINE__`, `__func__`)

12.6. Compilation conditionnelle (`#if`, `#ifdef`, `#ifndef`, `#elif`, `#else`, `#endif`, `#error`)

12.7. Gardes d'inclusion (*include guards*) vs `#pragma once` et technique des *X-macros*

### Chapitre 13 : Programmation modulaire, compilation séparée et bibliothèques

13.1. Séparation interface (`.h`) et implémentation (`.c`), unités de traduction

13.2. Encapsulation en C : pointeurs opaques (*opaque pointers* / types incomplets) et visibilité interne (`static`)

13.3. Compilation séparée, fichiers objets (`.o`), table des symboles (`nm`, `objdump`) et résolution par l'éditeur de liens

13.4. Bibliothèques statiques (`.a` avec `ar`) vs bibliothèques dynamiques (`.so` / `.dylib`)

13.5. Conception d'API C propre : préfixes de nommage, gestion d'erreurs cohérente et contrats mémoire

13.6. Introduction aux génériques en C : `void *`, macros paramétrées et `_Generic` (C11)

## PARTIE 5 — BIBLIOTHÈQUE STANDARD, FICHIERS ET GESTION D'ERREURS

### Chapitre 14 : Entrées/sorties sur fichiers (`<stdio.h>`)

14.1. Flux de fichiers (`FILE *`), modes d'ouverture (`fopen`, `fclose`) et gestion des erreurs

14.2. Lecture et écriture de fichiers texte (`fgets`, `fputs`, `fprintf`, `fscanf`, `getline`)

14.3. Lecture et écriture de fichiers binaires (`fread`, `fwrite`) et portabilité des formats

14.4. Positionnement dans un fichier (`fseek`, `ftell`, `rewind`, `fgetpos`/`fsetpos`)

14.5. Détection de fin de fichier (`feof`) et d'erreurs d'E/S (`ferror`, `clearerr`)

14.6. Fichiers temporaires, renommage, suppression et mise en tampon (`setvbuf`, `fflush`)

### Chapitre 15 : Bibliothèque standard C et gestion des erreurs

15.1. Stratégies de gestion d'erreurs en C : valeurs de retour, `errno`, `perror`, `strerror`

15.2. Programmation défensive : assertions (`assert`, `_Static_assert`), préconditions et invariants

15.3. Utilitaires généraux (`<stdlib.h>`) : conversions sûres, `qsort`, `bsearch`, `atexit`, `exit` vs `abort`

15.4. Mathématiques (`<math.h>`, `-lm`) et gestion des cas particuliers flottants (`NaN`, `Inf`, `<fenv.h>`)

15.5. Temps et dates (`<time.h>`) : `time_t`, `clock_gettime`, mesure de durée et formatage (`strftime`)

15.6. Nombres pseudo-aléatoires : limites de `rand()` et générateurs modernes (PCG, Xoshiro, sources système)

15.7. Gestion basique des signaux ISO C (`<signal.h>`) et sauts non locaux (`setjmp`/`longjmp`)

## PARTIE 6 — OUTILLAGE, BUILD, DÉBOGAGE, TESTS ET QUALITÉ

### Chapitre 16 : Systèmes de build

16.1. Automatisation avec `make` : règles, cibles, dépendances et variables

16.2. Makefiles professionnels : règles de motifs, dépendances automatiques (`-MMD -MP`), cibles `.PHONY`, modes debug/release

16.3. Introduction à CMake : `CMakeLists.txt`, cibles, bibliothèques et build hors-source (*out-of-source*)

16.4. Utilisation de `pkg-config` et intégration de bibliothèques externes

### Chapitre 17 : Débogage, sanitizers et analyse dynamique

17.1. Débogage interactif avec GDB et LLDB (points d'arrêt, pas à pas, *watchpoints*, *backtrace*, inspection mémoire et registres)

17.2. Analyse des *core dumps* et diagnostic méthodique des *segmentation faults*

17.3. AddressSanitizer (ASan) et LeakSanitizer (LSan) : détection de bugs mémoire à l'exécution

17.4. UndefinedBehaviorSanitizer (UBSan) et ThreadSanitizer (TSan)

17.5. Valgrind (`memcheck`, `cachegrind`) sur Linux et outils équivalents sur macOS (`leaks`, Instruments)

### Chapitre 18 : Tests, analyse statique et qualité de code

18.1. Tests unitaires en C : harnais minimal avec `assert` et frameworks (Unity, Criterion, Check)

18.2. Tests d'intégration, mocks/stubs par pointeurs de fonctions ou édition de liens

18.3. Fuzzing en C avec `libFuzzer` / AFL++ pour détecter crashs et corruptions mémoire

18.4. Analyse statique (`clang-tidy`, `cppcheck`, `-fanalyzer` de GCC)

18.5. Formatage automatique (`clang-format`), conventions de style et revue de code C

18.6. Documentation technique (Doxygen, contrats dans les en-têtes `.h`) et intégration continue (GitHub Actions pour C)

## PARTIE 7 — ALGORITHMIQUE ET STRUCTURES DE DONNÉES EN C

### Chapitre 19 : Structures de données linéaires implémentées en C

19.1. Complexité temporelle et spatiale (notation Big O) et impact réel de la localité de cache

19.2. Tableau dynamique générique (*dynamic array* / *vector*) avec croissance amortie

19.3. Chaîne dynamique (*string builder*) et tranches de chaînes (*string views* / *slices*)

19.4. Listes simplement et doublement chaînées (dont listes intrusives)

19.5. Piles (*stacks*), files (*queues*) et tampons circulaires (*ring buffers*)

### Chapitre 20 : Structures de données associatives et hiérarchiques en C

20.1. Tables de hachage : fonctions de hachage, gestion des collisions (chaînage vs adressage ouvert) et redimensionnement

20.2. Arbres binaires et arbres binaires de recherche (BST)

20.3. Arbres équilibrés (AVL / Red-Black) et B-Trees : principes et implémentation

20.4. Tas binaires (*heaps*) et files de priorité (*priority queues*)

20.5. Tries (arbres préfixes) et graphes (listes d'adjacence, BFS, DFS, Dijkstra)

### Chapitre 21 : Algorithmes fondamentaux et techniques en C

21.1. Algorithmes de recherche (linéaire, binaire, bornes inférieure/supérieure)

21.2. Algorithmes de tri (insertion, fusion, rapide, tri par tas, tri radix) et usage de `qsort`

21.3. Techniques algorithmiques : diviser pour régner, glouton, programmation dynamique et mémoïsation

21.4. Manipulation de bits avancée (*bit-twiddling*), bitsets et filtres de Bloom

## PARTIE 8 — PROGRAMMATION SYSTÈME POSIX (LINUX / MACOS)

### Chapitre 22 : Appels système et fichiers bas niveau

22.1. Espace utilisateur (*user space*) vs espace noyau (*kernel space*) et appels système (*syscalls*)

22.2. Descripteurs de fichiers et E/S non tamponnées (`open`, `read`, `write`, `close`, `lseek`)

22.3. Gestion des lectures/écritures partielles et des interruptions système (`EINTR`)

22.4. Métadonnées, répertoires et permissions (`stat`, `opendir`/`readdir`, `chmod`, liens durs et symboliques)

22.5. Redirection de descripteurs (`dup`, `dup2`), `fcntl` et verrouillage de fichiers

22.6. Projection mémoire de fichiers (`mmap`, `munmap`) et entrées/sorties à haute performance

### Chapitre 23 : Processus, signaux et communication inter-processus (IPC)

23.1. Cycle de vie d'un processus : `fork`, famille `exec`, `wait`/`waitpid`, processus zombies et orphelins

23.2. Variables d'environnement, groupes de processus et sessions

23.3. Signaux POSIX en profondeur : `sigaction`, masques de signaux et fonctions *async-signal-safe*

23.4. Tubes anonymes (`pipe`) et tubes nommés (FIFO / `mkfifo`)

23.5. Mémoire partagée POSIX (`shm_open` + `mmap`) et sémaphores

23.6. Sockets Unix locaux (`AF_UNIX`) et communication entre processus locaux

### Chapitre 24 : Concurrence et programmation multithread

24.1. Threads POSIX (`pthread`) et threads standard C11 (`<threads.h>`)

24.2. Conditions de course (*data races*), exclusion mutuelle (`pthread_mutex_t`) et interblocages (*deadlocks*)

24.3. Variables de condition (`pthread_cond_t`), barrières et verrous lecteur/rédacteur (`rwlock`)

24.4. Patron producteur-consommateur et pool de threads (*thread pool*)

24.5. Opérations atomiques (`<stdatomic.h>`) et modèle mémoire C11 (*memory ordering*)

24.6. Débogage de la concurrence (ThreadSanitizer, reproductibilité et conception minimisant le partage)

## PARTIE 9 — PROGRAMMATION RÉSEAU EN C

### Chapitre 25 : Sockets TCP/UDP et protocoles réseau

25.1. Rappels réseau essentiels pour le programmeur C (IPv4/IPv6, TCP, UDP, ports, ordre réseau `htons`/`htonl`)

25.2. API Sockets POSIX : `getaddrinfo`, `socket`, `bind`, `listen`, `accept`, `connect`

25.3. Client et serveur TCP : gestion du flux d'octets (*framing*, lectures/écritures partielles)

25.4. Client et serveur UDP : datagrammes, pertes et limites MTU

25.5. Gestion des délais d'attente (*timeouts*), `SO_REUSEADDR` et arrêt gracieux (`shutdown`)

25.6. Sérialisation binaire portable et analyse de protocoles texte (sous-ensemble HTTP/1.1)

### Chapitre 26 : Serveurs concurrents et E/S multiplexées

26.1. Modèles de concurrence serveur : multi-processus, multi-thread et boucle d'événements (*event loop*)

26.2. Sockets non bloquantes (`O_NONBLOCK`, `EAGAIN`/`EWOULDBLOCK`)

26.3. Multiplexage d'E/S portable : `select` et `poll`

26.4. Multiplexage haute performance : `epoll` (Linux) et `kqueue` (macOS/BSD)

26.5. Introduction à TLS en C (intégration d'OpenSSL ou mbedTLS)

## PARTIE 10 — PERFORMANCE, BAS NIVEAU, SÉCURITÉ ET PORTABILITÉ

### Chapitre 27 : Optimisation, matériel et lecture d'assembleur

27.1. Méthodologie d'optimisation : mesurer avant d'optimiser (micro-benchmarks et pièges de mesure)

27.2. Profilage CPU et mémoire (`perf`, Instruments, flamegraphs)

27.3. Hiérarchie des caches CPU, localité spatiale/temporelle, *AoS vs SoA* et *false sharing*

27.4. Lire l'assembleur généré par le compilateur (`-S`, `objdump`, Compiler Explorer) et conventions d'appel (ABI)

27.5. Optimisations du compilateur (`-O2`, `-O3`, LTO, PGO), auto-vectorisation et aperçu des intrinsèques SIMD

### Chapitre 28 : Sécurité en C et programmation robuste

28.1. Vulnérabilités mémoire classiques : *buffer overflow* (pile/tas), *use-after-free*, *format string vulnerabilities*

28.2. Dépassements d'entiers et erreurs de signe dans les calculs de taille d'allocation

28.3. Protections modernes du compilateur et du système (ASLR, NX/DEP, stack canaries, `_FORTIFY_SOURCE`, PIE, RELRO)

28.4. Écriture de parseurs défensifs sur entrées non fiables et règles SEI CERT C

28.5. Gestion sécurisée des données sensibles en mémoire (effacement explicite non supprimé par le compilateur)

### Chapitre 29 : Portabilité, interopérabilité (FFI) et embarqué

29.1. Écrire du C portable entre Linux, macOS et Windows (différences POSIX/Win32, tailles de types, alignement)

29.2. Interopérabilité (FFI) : appeler une bibliothèque C depuis Python (`ctypes`/`cffi`), Rust ou C++ (`extern "C"`)

29.3. Spécificités du C embarqué (*freestanding C*) : `volatile`, registres mappés en mémoire (MMIO), interruptions et programmation sans `malloc`

## PARTIE 11 — PROJETS PRATIQUES PROGRESSIFS ET PORTFOLIO

### Chapitre 30 : Mini-projets fondamentaux

30.1. Calculatrice d'expressions en ligne de commande (parsing et validation robuste)

30.2. Outil CLI de traitement de texte façon `wc` / `grep` minimal (fichiers, `getopt`, flux)

30.3. Gestionnaire de contacts ou de tâches persistant en fichier binaire et CSV

30.4. Outil `hexdump` (`xxd` minimal) et encodeur/décodeur Base64 ou RLE

### Chapitre 31 : Projets structures de données et mémoire

31.1. Bibliothèque générique de structures de données (vecteur, chaîne dynamique, table de hachage) testée sous ASan/UBSan

31.2. Allocateur mémoire personnalisé (*arena* et implémentation pédagogique de `malloc`/`free`)

31.3. Parseur JSON complet en C pur (lexer, AST, gestion stricte de la mémoire et fuzzing)

31.4. Base de données clé-valeur persistante sur disque (index en mémoire et journal d'écriture)

### Chapitre 32 : Projets programmation système et réseau

32.1. Mini-shell Unix (`fork`, `exec`, `pipe`, redirections, signaux et commandes internes)

32.2. Serveur HTTP/1.1 statique concurrent (sockets, `poll`/`epoll`/`kqueue`, gestion des erreurs et sécurité des chemins)

32.3. Serveur de chat TCP ou cache en mémoire façon Redis minimal (protocole réseau et multiplexage)

32.4. Analyseur de format binaire réel (en-têtes PNG, WAV ou ELF)

### Chapitre 33 : Projet final — Système complet en C de bout en bout

33.1. Spécification, architecture modulaire et conception des interfaces `.h`

33.2. Stratégie de gestion mémoire, gestion d'erreurs et journalisation

33.3. Implémentation incrémentale et système de build (Makefile / CMake)

33.4. Suite de tests unitaires, tests d'intégration et campagne de fuzzing

33.5. Audit mémoire et sécurité (ASan, UBSan, TSan, analyse statique)

33.6. Profilage et optimisation mesurée des performances

33.7. Documentation technique, benchmarks reproductibles et CI GitHub Actions

## PARTIE 12 — PROFESSIONNALISATION ET CARRIÈRE EN C / SYSTÈME

### Chapitre 34 : Lecture de code C réel et bonnes pratiques d'ingénieur

34.1. Lire et analyser des bases de code C de référence (SQLite, Redis, Git, curl, musl libc)

34.2. Architecture et maintenance de grands projets C (stabilité API/ABI, gestion de versions)

34.3. Revue de code orientée sûreté mémoire, concurrence et portabilité

34.4. Contribution à des projets Open Source en C

### Chapitre 35 : Préparation aux entretiens techniques C / Système

35.1. Questions fondamentales sur le langage C, le préprocesseur et l'*Undefined Behavior*

35.2. Exercices sur les pointeurs, l'arithmétique mémoire, l'alignement et les opérations bit à bit

35.3. Algorithmique et structures de données codées en C sans fuite mémoire

35.4. Questions de programmation système (processus, mémoire virtuelle, fichiers, concurrence, réseau)

35.5. Débogage en direct et relecture de code bogué ou vulnérable

35.6. Construction du portfolio GitHub et spécialisations (système, embarqué, noyau, réseau, sécurité, HPC)
