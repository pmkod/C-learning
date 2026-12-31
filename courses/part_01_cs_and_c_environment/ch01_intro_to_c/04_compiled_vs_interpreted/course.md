# 1.4. Langages compilés vs interprétés : du code source au binaire exécutable

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 1 — Introduction au langage C
- **Point du sommaire** : `1.4. Langages compilés vs interprétés : du code source au binaire exécutable` (`sources/table_of_contents.md`)

---

## 1. Intuition

Un processeur (x86-64, ARM64) ne sait pas lire directement un fichier texte contenant `int x = a + b;`. Il exécute uniquement des suites d'octets encodant des **instructions machine** propres à son jeu d'instructions (*ISA — Instruction Set Architecture*).

Pour combler l'écart entre le code source écrit par le développeur et le matériel, l'informatique utilise principalement trois modèles d'exécution : la **compilation native anticipée (AOT)** (modèle du C), l'**interprétation** (ou exécution sur bytecode, comme CPython) et la **compilation hybride / JIT** (JVM, V8). Comprendre ces modèles explique concrètement la vitesse d'exécution du C, le rôle du compilateur et pourquoi un binaire compilé sur macOS x86-64 ne s'exécute pas directement sur un Raspberry Pi ARM Linux.

---

## 2. Explication structurée

### Comparaison des modèles d'exécution

```text
[ Modèle compilé natif (C, Rust, C++) ]
Code source (.c) --(compilateur + linker)--> Binaire natif (Mach-O / ELF / PE) --(OS)--> Exécution directe sur CPU

[ Modèle interprété / bytecode (CPython) ]
Code source (.py) --(compilation interne)--> Bytecode (.pyc) --(VM CPython)--> Décodage et exécution à la volée sur CPU

[ Modèle hybride JIT (Java JVM, JavaScript V8) ]
Code source --> Bytecode --> Interprétation + compilation JIT des boucles chaudes en code machine
```

| Critère | Compilé natif (C) | Bytecode + Interpréteur (CPython) | Bytecode + JIT (JVM / V8) |
| :--- | :--- | :--- | :--- |
| **Traduction en code machine** | Avant l'exécution (*Ahead-Of-Time*). | Jamais (la VM exécute le bytecode instruction par instruction en C). | Pendant l'exécution (*Just-In-Time*) sur les portions fréquemment exécutées. |
| **Démarrage (*startup*)** | Quasi instantané (quelques millisecondes). | Rapide, mais charge l'interpréteur et les modules. | Plus lent (démarrage VM + phase de chauffe JIT). |
| **Performance brute (boucles numériques)** | Très élevée (surtout avec `-O2` / `-O3`). | Lente en boucles pures (typage dynamique, allocations d'objets). | Élevée après chauffe, mais mémoire consommée plus forte. |
| **Portabilité du produit généré** | **Code source portable**, mais **binaire lié à un OS + CPU** précis. | Script portable partout où l'interpréteur est installé. | Bytecode portable partout où la VM est installée. |
| **Détection d'erreurs de types/syntaxe** | Avant toute exécution, sur tout le programme. | Erreurs de types souvent découvertes uniquement lorsque la ligne est exécutée. | Statique (Java) ou dynamique (JS) selon le langage. |

### Qu'y a-t-il dans un binaire exécutable ?

Le fichier produit par `cc` n'est pas uniquement du code machine brut : c'est un conteneur structuré conforme au format de l'OS cible :
- **ELF** (*Executable and Linkable Format*) sur Linux et la majorité des Unix ;
- **Mach-O** sur macOS ;
- **PE** (*Portable Executable*, `.exe`) sur Windows.

Ce conteneur rassemble :
- des en-têtes indiquant l'architecture CPU cible et le point d'entrée ;
- le code machine des fonctions (section `.text` / `__TEXT`) ;
- les constantes et variables globales initialisées ;
- la liste des bibliothèques dynamiques requises (par exemple `libc` / `libSystem`) que le chargeur du système d'exploitation reliera au lancement du processus.

### L'impact des optimisations du compilateur (`-O0` vs `-O2`)

Parce que la compilation a lieu **avant** l'exécution, le compilateur peut investir du temps pour analyser le graphe de contrôle et les registres afin de produire un code machine bien plus rapide :
- En **`-O0`** (mode par défaut), le compilateur traduit fidèlement chaque ligne sans réorganiser les instructions, ce qui facilite le débogage pas à pas mais génère de nombreux accès mémoire inutiles.
- En **`-O2`**, le compilateur conserve les variables dans les registres CPU, déroule ou vectorise certaines boucles, supprime les calculs redondants et inline les petites fonctions.

---

## 3. Pratique / Code

Le programme [`exercises/sum_loop_benchmark.c`](exercises/sum_loop_benchmark.c) exécute une boucle de 50 millions d'itérations et mesure le temps CPU consommé avec `clock()` (`<time.h>`, portable ISO C17).

```c
for (uint64_t i = 1ULL; i <= iterations; ++i) {
    accumulator += (i * 3ULL + 1ULL) ^ (i >> 2);
}
```

Compilation et exécution en mode non optimisé (`-O0`) puis optimisé (`-O2`) depuis la racine du projet :

```bash
# 1. Compilation sans optimisation (-O0)
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -O0 \
  "courses/part_01_cs_and_c_environment/ch01_intro_to_c/04_compiled_vs_interpreted/exercises/sum_loop_benchmark.c" \
  -o sum_o0 && ./sum_o0

# 2. Compilation optimisée (-O2)
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -O2 \
  "courses/part_01_cs_and_c_environment/ch01_intro_to_c/04_compiled_vs_interpreted/exercises/sum_loop_benchmark.c" \
  -o sum_o2 && ./sum_o2
```

Sortie réelle vérifiée (macOS x86_64, Apple Clang 17 ; les durées exactes dépendent du processeur) :

```text
# Avec -O0 :
Iterations   : 50000000
Resultat     : 3753842004153696
Temps CPU    : 125.20 ms (CLOCKS_PER_SEC = 1000000)

# Avec -O2 :
Iterations   : 50000000
Resultat     : 3753842004153696
Temps CPU    : 20.33 ms (CLOCKS_PER_SEC = 1000000)
```

Observations concrètes :
- Le résultat numérique est strictement identique (`3753842004153696`).
- Le simple passage de `-O0` à `-O2` divise ici le temps CPU par environ **6** sans changer une seule ligne de code C.
- Vous pouvez inspecter le type exact du binaire généré avec la commande `file ./sum_o2` (qui affiche par exemple `Mach-O 64-bit executable x86_64` sur macOS Intel, ou `ELF 64-bit LSB executable` sur Linux).

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Mesurer la performance d'un programme C compilé en `-O0`** | En `-O0`, le compilateur n'utilise quasiment pas d'optimisations registres/boucles : les mesures ne reflètent pas les performances réelles du C. | Toujours mesurer les performances en mode optimisé (`-O2`), tout en conservant `-O0 -g` (ou `-Og -g`) pour le débogage. |
| **Copier un binaire compilé vers une autre architecture ou un autre OS** | Un binaire ELF Linux x86-64 ne s'exécute pas sur macOS ARM64 (format exécutable, appels système et jeu d'instructions différents). | Distribuer le code source avec un système de build portable (`Makefile`/CMake) ou cross-compiler explicitement pour chaque cible. |
| **Oublier d'afficher ou d'utiliser le résultat dans un benchmark** | Avec `-O2`, si `accumulator` n'était jamais utilisé après la boucle, le compilateur pourrait supprimer entièrement la boucle (*dead code elimination*). | Toujours consommer le résultat calculé (affichage, retour, ou barrière de benchmark) pour empêcher son élimination par l'optimiseur. |

---

## 5. Vérification

### Questions de compréhension

1. Quelle est la différence entre la portabilité du **code source C** et la portabilité d'un **binaire compilé** ?
2. Quels sont les formats de fichiers exécutables natifs utilisés respectivement sur Linux, macOS et Windows ?
3. Pourquoi le même programme C s'exécute-t-il souvent plusieurs fois plus vite compilé avec `-O2` qu'avec `-O0` ?

### Mini-exercice pratique

1. Compile [`exercises/sum_loop_benchmark.c`](exercises/sum_loop_benchmark.c) avec `-O0`, `-O2` et `-O3`.
2. Exécute `file` et `size` sur le binaire compilé en `-O0` puis sur celui compilé en `-O2`, et compare la taille de la section de code (`__TEXT` sur macOS / `text` sur Linux).
3. Supprime les binaires temporaires après tes tests.

---

## 6. À retenir

- Le C est un langage **compilé nativement (AOT)** : le code source est traduit en instructions machine avant l'exécution, dans un binaire spécifique à un OS et une architecture CPU (ELF, Mach-O, PE).
- Contrairement à un langage interprété, le C n'impose pas de machine virtuelle à l'exécution et vérifie les types statiquement avant le lancement.
- Les niveaux d'optimisation du compilateur (`-O0` vs `-O2`) transforment radicalement l'efficacité du code machine généré.

---

## Références

- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Chapitre 1 (« A Tour of Computer Systems »).
- K. N. King, *C Programming: A Modern Approach* (2e éd.) — Chapitre 2.
- Documentation GCC — *Options That Control Optimization* (`gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html`).
- `cppreference.com` (section C) — `clock` et `CLOCKS_PER_SEC` (`<time.h>`).
