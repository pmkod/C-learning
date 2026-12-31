# 3.4. Configuration de l'éditeur (VS Code / éditeur terminal, `clangd`, `clang-format`)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 3 — Environnement de développement et outillage de base
- **Point du sommaire** : `3.4.` Configuration de l'éditeur (VS Code / éditeur terminal, `clangd`, `clang-format`)

---

## 1. Intuition

Écrire du code C dans un simple éditeur de texte brut oblige à attendre chaque compilation manuelle pour repérer une faute de type, un en-tête manquant ou une incohérence de formatage. Les outils modernes de l'écosystème LLVM résolvent ces deux problèmes indépendamment de l'éditeur choisi (VS Code, Neovim, Helix, Emacs) : **`clangd`** analyse le code en temps réel via le protocole LSP (*Language Server Protocol*) en utilisant exactement les mêmes options que votre compilateur, et **`clang-format`** applique mécaniquement des règles de mise en forme identiques sur tous les fichiers du projet.

## 2. Explication structurée

### 2.1. Architecture éditeur + `clangd` + `compile_commands.json`

`clangd` est un serveur de langage basé sur le front-end de Clang. Pour analyser un projet C avec précision (chemins `-I`, macros `-D`, standard `-std=c17`), il s'appuie sur une base de données de compilation appelée **`compile_commands.json`** (ou un fichier `.clangd` pour des projets simples) :

```text
Éditeur (VS Code / Neovim / Emacs)
        │  LSP (JSON-RPC : diagnostics, go-to-definition, renommage, survol)
        ▼
     clangd  ◄────  compile_commands.json (ou .clangd)
        │
        ▼
Analyse syntaxique et sémantique identique à Clang
```

Comment générer `compile_commands.json` :
- Avec **CMake** : `cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON`
- Avec **Make** : `bear -- make` (via l'outil `bear` disponible sous Linux et macOS via Homebrew)
- Pour de petits exercices autonomes sans build system : créer un fichier `.clangd` à la racine du projet :

```yaml
CompileFlags:
  Add: [-std=c17, -Wall, -Wextra, -Wpedantic]
```

### 2.2. Rôle et configuration de `clang-format`

`clang-format` reformate automatiquement le code source selon un fichier **`.clang-format`** placé à la racine du projet (et versionné dans Git). Cela supprime les débats de style et rend les `git diff` propres et lisibles.

Paramètres courants d'un `.clang-format` adapté au C :

| Clé `.clang-format` | Valeur recommandée | Effet concret |
| :--- | :--- | :--- |
| `BasedOnStyle` | `LLVM` | Base cohérente et maintenue par le projet LLVM |
| `IndentWidth` / `TabWidth` | `4` | Indentation claire sur 4 espaces |
| `UseTab` | `Never` | Espaces uniquement (affichage identique sur tous les terminaux) |
| `ColumnLimit` | `100` | Limite la longueur des lignes à 100 caractères |
| `BreakBeforeBraces` | `Attach` | Accolade ouvrante en fin de ligne (`if (cond) {`) |
| `PointerAlignment` | `Right` | `const int *ptr` (rappelle que `*` s'attache au déclarateur, pas au type de base) |
| `SortIncludes` | `CaseSensitive` | Trie les directives `#include` par ordre alphabétique |

### 2.3. Mise en place dans VS Code et dans les éditeurs terminal

- **VS Code** : installer l'extension officielle `llvm-vs-code-extensions.vscode-clangd` (et désactiver l'IntelliSense de `ms-vscode.cpptools` si présent afin d'éviter deux moteurs en conflit), puis activer `"editor.formatOnSave": true`.
- **Éditeurs terminal** : Neovim (`nvim-lspconfig` / `vim.lsp.config`), Helix et Emacs détectent nativement `clangd` dès qu'il est disponible dans `PATH`.

### 2.4. Installation : macOS vs Linux

| Outil | macOS | Linux (Debian/Ubuntu) | Linux (Fedora) |
| :--- | :--- | :--- | :--- |
| `clangd` | Inclus avec Xcode Command Line Tools (`/usr/bin/clangd`) ou `brew install llvm` | `sudo apt install clangd` | `sudo dnf install clang-tools-extra` |
| `clang-format` | Non inclus dans CLT par défaut : `brew install clang-format` | `sudo apt install clang-format` | `sudo dnf install clang-tools-extra` |
| `bear` (optionnel) | `brew install bear` | `sudo apt install bear` | `sudo dnf install bear` |

## 3. Pratique / Code

Configuration de formatage : [`exercises/.clang-format`](exercises/.clang-format)

```yaml
BasedOnStyle: LLVM
IndentWidth: 4
TabWidth: 4
UseTab: Never
ColumnLimit: 100
BreakBeforeBraces: Attach
PointerAlignment: Right
SpaceAfterCStyleCast: false
SortIncludes: CaseSensitive
```

Fichier source complet formaté selon ces règles : [`exercises/format_sample.c`](exercises/format_sample.c) (extrait clé) :

```c
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct sensor_batch {
    const char *label;
    const double *readings;
    size_t count;
};

static double compute_mean(const double *readings, size_t count) {
    if (readings == NULL || count == 0) {
        return 0.0;
    }
    double sum = 0.0;
    for (size_t i = 0; i < count; ++i) {
        sum += readings[i];
    }
    return sum / (double)count;
}
```

### Vérification du formatage, compilation et exécution (depuis la racine du projet)

```sh
# Si clang-format est installé, vérifier sans modifier le fichier :
clang-format --dry-run --Werror \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/04_editor_clangd_clang_format/exercises/format_sample.c

# Compilation et exécution :
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=address,undefined \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/04_editor_clangd_clang_format/exercises/format_sample.c \
  -o ./format_sample && ./format_sample
```

### Sortie réelle vérifiée

```text
Capteur : CPU_CORE_0 | Mesures : 4 | Moyenne : 50.50 C
```

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| Activer à la fois `clangd` et l'IntelliSense C/C++ de Microsoft dans VS Code | Les deux moteurs affichent des diagnostics redondants ou contradictoires et ralentissent l'éditeur | Choisir un seul serveur de langage (de préférence `clangd`) et désactiver l'autre |
| Utiliser `clangd` sans `compile_commands.json` ni `.clangd` | `clangd` ignore vos flags (`-std=c17`, `-Iinclude`) et remonte de faux positifs | Générer `compile_commands.json` ou maintenir un fichier `.clangd` à la racine |
| Choisir `PointerAlignment: Left` (`int* a, b;`) en C | Donne l'illusion visuelle que `b` est aussi un pointeur, alors que `b` est un `int` | Préférer `PointerAlignment: Right` (`int *a;`) et déclarer une variable par ligne |
| Croire qu'un éditeur sans erreur rouge garantit un code compilable sans warning | `clangd` peut utiliser des flags différents de votre commande `cc` ou ne pas refléter l'édition de liens | Toujours valider par une vraie compilation complète (`cc` / `make` / `cmake`) |
| Committer `compile_commands.json` dans Git | Ce fichier contient des chemins absolus propres à votre machine | L'ajouter dans `.gitignore` et le régénérer localement via CMake ou `bear` |

## 5. Vérification

### Questions de compréhension

1. Quelle est la différence de rôle entre `clangd` et `clang-format` ?
2. Pourquoi le fichier `compile_commands.json` est-il utile sur un projet C composé de plusieurs dossiers et en-têtes ?
3. Pourquoi `PointerAlignment: Right` reflète-t-il mieux la grammaire réelle des déclarateurs en C ?

### Mini-exercice pratique

1. Vérifiez dans votre terminal si `clangd` et `clang-format` sont installés (`command -v clangd clang-format`).
2. Déformatez volontairement l'indentation de `format_sample.c` dans une copie temporaire, puis appliquez `clang-format -i` avec le fichier `.clang-format` fourni pour observer la remise en forme automatique.

## 6. À retenir

- `clangd` apporte complétion sémantique, navigation dans les symboles et diagnostics temps réel dans presque tous les éditeurs modernes (VS Code, Neovim, Helix, Emacs).
- `compile_commands.json` (ou `.clangd`) synchronise les options d'analyse de `clangd` avec celles du compilateur réel.
- `.clang-format` garantit un style homogène et automatisable sur tout le dépôt.
- L'analyse de l'éditeur ne remplace jamais une compilation complète avec avertissements stricts et sanitizers.

## Références

- LLVM Project, *clangd Documentation* (`clangd.llvm.org`).
- LLVM Project, *Clang-Format Style Options* (`clang.llvm.org/docs/ClangFormatStyleOptions.html`).
- LLVM Project, *JSON Compilation Database Format Specification* (`clang.llvm.org/docs/JSONCompilationDatabase.html`).
