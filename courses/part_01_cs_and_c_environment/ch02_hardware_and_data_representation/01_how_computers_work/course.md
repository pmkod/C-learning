# 2.1. Fonctionnement d'un ordinateur : CPU, registres, mémoire vive (RAM), caches et bus

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 2 — Architecture matérielle et représentation des données
- **Point du sommaire** : `2.1. Fonctionnement d'un ordinateur : CPU, registres, mémoire vive (RAM), caches et bus` (`sources/table_of_contents.md`)

---

## 1. Intuition

En langage C, vous manipulez directement des adresses mémoire, des tableaux contigus et des types numériques de taille fixe. Sans représentation claire de l'architecture matérielle sous-jacente, deux boucles C qui effectuent exactement le même nombre d'additions peuvent présenter un écart de vitesse d'un facteur 4 ou 10 sans raison apparente dans le code source.

Comprendre le rôle exact du **CPU**, des **registres**, de la **hiérarchie de caches (L1/L2/L3)**, de la **RAM** et des **bus** explique concrètement comment vos instructions C sont exécutées et pourquoi l'organisation des données en mémoire gouverne la performance réelle d'un programme.

---

## 2. Explication structurée

### Architecture de von Neumann et cycle d'exécution

Les ordinateurs actuels reposent sur le modèle de **von Neumann** : les **instructions machine** et les **données** résident dans une même mémoire principale (RAM) adressable octet par octet.

```text
+---------------------------------------------------------------+
|                        CPU (Processeur)                       |
|  [ Unité de contrôle ]     [ UAL (Arithmétique & Logique) ]   |
|  [ Registres généraux, PC/RIP, SP/RSP ]                       |
|  [ Cache L1i / L1d  -->  Cache L2  -->  Cache L3 partagé ]    |
+-------------------------------+-------------------------------+
                                |  Bus système (adresses, données, contrôle)
                                v
+---------------------------------------------------------------+
|                    Mémoire vive (RAM / DRAM)                  |
|         (Code exécutable, pile, tas, données globales)        |
+-------------------------------+-------------------------------+
                                |  Bus d'E/S (PCIe, NVMe, USB, réseau)
                                v
+---------------------------------------------------------------+
|             Stockage persistant (SSD/HDD) & E/S               |
+---------------------------------------------------------------+
```

Chaque cœur CPU exécute en continu le cycle **Fetch – Decode – Execute** :
1. **Fetch (récupération)** : lit l'instruction pointée par le registre compteur ordinal (*Program Counter*, `PC` / `RIP` sur x86-64).
2. **Decode (décodage)** : l'unité de contrôle identifie l'opération (`ADD`, `MOV`, `CMP`, saut conditionnel) et les registres ou adresses concernés.
3. **Execute (exécution)** : l'Unité Arithmétique et Logique (UAL) ou l'unité flottante effectue le calcul et écrit le résultat dans un registre ou en mémoire.

### Rôle de chaque composant pour le programmeur C

- **Registres CPU** : emplacements mémoire directement câblés dans le cœur (par ex. 16 registres généraux 64 bits sur x86-64, 31 sur ARM64). Les variables locales fréquemment utilisées en `-O2` vivent directement dans des registres plutôt qu'en RAM.
- **Bus (adresses, données, contrôle)** : pistes matérielles qui transportent les adresses mémoire demandées, les octets lus/écrits et les signaux de synchronisation entre CPU, RAM et périphériques.
- **RAM (DRAM)** : mémoire principale volatile contenant les processus actifs. Sa latence (environ 50 à 100 ns) est **des dizaines à des centaines de fois plus lente** qu'un cycle CPU (environ 0,3 ns à 3 GHz).
- **Caches L1, L2, L3 (SRAM)** : petites mémoires très rapides placées entre les registres et la RAM. Lorsqu'un octet en RAM est lu, le matériel charge en réalité une **ligne de cache** entière (généralement **64 octets** contigus).

### Hiérarchie mémoire et localité

| Niveau mémoire | Capacité typique | Latence approximative | Caractéristique clé |
| :--- | :--- | :--- | :--- |
| **Registres** | Quelques centaines d'octets / cœur | < 1 cycle (~0,3 ns) | Accès direct par les instructions CPU. |
| **Cache L1** (L1i + L1d) | 32 à 128 Kio / cœur | ~1 ns (3–5 cycles) | Séparé instructions / données. |
| **Cache L2** | 256 Kio à 2 Mio / cœur | ~3–5 ns | Propre à chaque cœur ou groupe de cœurs. |
| **Cache L3** | 8 à 128 Mio | ~10–20 ns | Partagé entre les cœurs d'un processeur. |
| **RAM (DDR4/DDR5)** | 8 Go à 1 To+ | ~50–100 ns | Volatile ; stocke le processus en cours. |
| **SSD NVMe** | 256 Go à plusieurs To | ~10–100 µs | Persistant ; accès via appels système et tampon noyau. |

Cette hiérarchie exploite deux principes fondamentaux :
- **Localité spatiale** : si le programme accède à l'adresse `A`, il est très probable qu'il accède bientôt aux adresses voisines (`A + 4`, `A + 8`...). Comme une ligne de cache charge 64 octets d'un coup, parcourir un tableau contigu séquentiellement déclenche très peu de défauts de cache (*cache misses*).
- **Localité temporelle** : une donnée récemment utilisée a de fortes chances d'être réutilisée rapidement et reste donc présente dans L1/L2.

---

## 3. Pratique / Code

Le programme [`exercises/cache_locality_demo.c`](exercises/cache_locality_demo.c) alloue une matrice carrée contiguë de `2048 × 2048` entiers (`16 MiB`) et additionne tous ses éléments de deux manières mathématiquement identiques :
1. **Ligne par ligne (*row-major*)** : accès consécutifs en mémoire (`index` augmente de `+1`, soit `+4` octets), exploitant pleinement les lignes de cache de 64 octets.
2. **Colonne par colonne** : chaque itération saute de `2048 * 4 = 8192` octets en mémoire, provoquant un défaut de cache presque à chaque lecture.

```c
/* Parcours ligne par ligne : acces contigus (excellente localite spatiale) */
for (size_t r = 0; r < rows; ++r) {
    for (size_t c = 0; c < cols; ++c) {
        sum_row += matrix[r * cols + c];
    }
}

/* Parcours colonne par colonne : saut de 8192 octets a chaque pas */
for (size_t c = 0; c < cols; ++c) {
    for (size_t r = 0; r < rows; ++r) {
        sum_col += matrix[r * cols + c];
    }
}
```

Compilation en `-O2` et exécution depuis la racine du projet :

```bash
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -O2 -g \
  "courses/part_01_cs_and_c_environment/ch02_hardware_and_data_representation/01_how_computers_work/exercises/cache_locality_demo.c" \
  -o cache_locality_demo && ./cache_locality_demo
```

Sortie réelle vérifiée (macOS x86_64, Apple Clang 17, `-O2`) :

```text
Matrice : 2048 x 2048 entiers (16 MiB)
Parcours ligne par ligne   : somme = 534773760, temps = 6.91 ms
Parcours colonne par colonne : somme = 534773760, temps = 27.06 ms
Rapport colonne / ligne    : 3.92x
```

Les deux boucles exécutent exactement `4 194 304` additions et produisent la même somme (`534773760`), mais le parcours colonne par colonne est **presque 4 fois plus lent** uniquement à cause de la hiérarchie de caches CPU.

---

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| **Évaluer la vitesse uniquement en comptant les opérations (Big O)** | Deux algorithmes de même complexité $O(N^2)$ peuvent différer d'un facteur 4 à 20 selon leur localité cache. | En C, privilégier les tableaux contigus et les parcours séquentiels alignés sur l'ordre de stockage en mémoire (*row-major*). |
| **Utiliser des listes chaînées par défaut pour des séquences parcourues fréquemment** | Chaque nœud alloué séparément sur le tas disperse les données en RAM et brise la prédiction du préchargeur matériel (*hardware prefetcher*). | Préférer un tableau dynamique contigu par défaut, et réserver les listes chaînées aux cas d'usage spécifiques (insertions/suppressions en $O(1)$ au milieu avec pointeur connu). |
| **Penser que le mot-clé `register` force le placement dans un registre CPU** | Les compilateurs modernes ignorent généralement `register` pour l'allocation de registres (leur analyse globale est meilleure) ; en C, `register` interdit simplement de prendre l'adresse `&` de la variable. | Laisser l'optimiseur (`-O2`) allouer les registres et concentrer ses efforts sur la disposition mémoire des données. |

---

## 5. Vérification

### Questions de compréhension

1. Quelles sont les trois étapes du cycle exécuté en boucle par un cœur CPU ?
2. Pourquoi la lecture d'un seul `int` (4 octets) en RAM amène-t-elle généralement 64 octets dans le cache L1 ?
3. Pourquoi le parcours colonne par colonne d'une matrice 2D stockée ligne par ligne en C est-il nettement plus lent que le parcours ligne par ligne ?

### Mini-exercice pratique

Modifie [`exercises/cache_locality_demo.c`](exercises/cache_locality_demo.c) pour tester trois tailles de matrices : `256 × 256` (256 Kio, qui tient dans le cache L2/L3), `1024 × 1024` (4 MiB) et `2048 × 2048` (16 MiB).
1. Compile avec `-O2` et observe l'évolution du ratio `colonne / ligne`.
2. Explique pourquoi le ratio est faible pour `256 × 256` et augmente fortement à `2048 × 2048`.

---

## 6. À retenir

- Le CPU exécute les instructions selon le cycle **Fetch – Decode – Execute** en s'appuyant sur des **registres** internes et des **bus** reliés à la RAM.
- L'écart de latence entre les registres (< 1 ns) et la RAM (~50–100 ns) rend la **hiérarchie de caches L1/L2/L3** déterminante.
- Les caches chargent la mémoire par **lignes de cache** (généralement 64 octets) : un accès séquentiel contigu (*row-major*) exploite la localité spatiale et accélère fortement l'exécution.
- En C, l'organisation des données en mémoire compte souvent autant que le nombre d'opérations arithmétiques.

---

## Références

- Randal E. Bryant & David R. O'Hallaron, *Computer Systems: A Programmer's Perspective* (3e éd.) — Chapitre 6 (« The Memory Hierarchy »).
- Ulrich Drepper (2007), *What Every Programmer Should Know About Memory*.
- David A. Patterson & John L. Hennessy, *Computer Organization and Design*.
