# 3.7. Git et GitHub pour un projet C (`.gitignore` adapté aux binaires et fichiers objets)

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 3 — Environnement de développement et outillage de base
- **Point du sommaire** : `3.7.` Git et GitHub pour un projet C (`.gitignore` adapté aux binaires et fichiers objets)

---

## 1. Intuition

Un projet C génère en permanence des fichiers dérivés par compilation : fichiers objets (`.o`), bibliothèques statiques (`.a`) ou dynamiques (`.so`, `.dylib`), exécutables binaires, dossiers de symboles de débogage (`.dSYM` sur macOS), fichiers `compile_commands.json` et répertoires `build/`. Ces artefacts dépendent de l'architecture CPU, du système d'exploitation et du compilateur local : ils ne doivent jamais être suivis dans Git. Un dépôt C propre ne versionne que les **sources et fichiers de configuration reproductibles** (`.c`, `.h`, `Makefile`/`CMakeLists.txt`, `.clang-format`, `.gitignore`, tests, documentation).

## 2. Explication structurée

### 2.1. Cycle de travail Git essentiel

Git enregistre des instantanés (*commits*) dans un historique local avant toute synchronisation avec un dépôt distant (GitHub) :

```text
Répertoire de travail ──(git add)──► Index (staging) ──(git commit)──► Dépôt local ──(git push)──► GitHub
```

| Commande | Rôle concret |
| :--- | :--- |
| `git status` | Vérifier les fichiers modifiés, indexés ou non suivis (à lancer avant tout `git add`) |
| `git diff` / `git diff --staged` | Relire ligne par ligne les modifications avant commit |
| `git add <fichier>` | Sélectionner précisément les fichiers sources à inclure (éviter `git add .` sans contrôle) |
| `git commit -m "..."` | Créer un commit atomique avec un message clair décrivant le changement technique |
| `git log --oneline --graph` | Inspecter l'historique des commits et branches |
| `git branch`, `git switch -c <branche>` | Isoler une fonctionnalité ou un correctif avant fusion (*merge* / Pull Request) |
| `git tag -a v1.0.0 -m "..."` | Marquer une version précise de l'historique (utilisable dans le build) |

### 2.2. Modèle de `.gitignore` adapté à un projet C (Linux et macOS)

```gitignore
# Fichiers prétraités, assembleur, objets et bibliothèques générés
*.i
*.s
*.o
*.obj
*.a
*.so
*.so.*
*.dylib

# Exécutables, répertoires de build et symboles de débogage macOS
a.out
*.out
*.exe
build/
bin/
*.dSYM/

# Dumps mémoire, outillage local et fichiers OS
core
core.*
vgcore.*
compile_commands.json
.cache/
.DS_Store
```

### 2.3. Pourquoi ne jamais versionner les binaires compilés

1. **Incompatibilité multi-plateforme** : un binaire Mach-O `arm64` compilé sur macOS ne s'exécute pas sur Linux `x86_64` (ELF).
2. **Inflation irréversible de l'historique** : Git stocke les fichiers binaires avec des deltas inefficaces ; chaque recompilation grossit définitivement le dossier `.git/`.
3. **Conflits impossibles à fusionner** : deux branches qui recompilent un même binaire génèrent un conflit binaire non fusionnable textuellement.
4. **Reproductibilité** : on reproduit un exécutable à partir d'un commit/tag Git et des options de build, notamment en injectant la version à la compilation via `-D`.

### 2.4. Relier Git et compilation avec `-D` et différences macOS vs Linux

Plutôt que d'éditer une version dans un `.c` à chaque build, `-DAPP_VERSION=\"1.0.0\"` définit la macro directement au préprocesseur (alimentable en CI via `git describe --tags --always` et `git rev-parse --short HEAD`). Côté plateforme, **macOS** génère des dossiers `<binaire>.dSYM/` avec `-g` et des `.DS_Store` (Git est fourni par Xcode Command Line Tools), tandis que **Linux** produit des bibliothèques `.so` et d'éventuels fichiers `core` / `vgcore.*` (Git s'installe via `apt` ou `dnf`).

## 3. Pratique / Code

Fichier source : [`exercises/version_tag_demo.c`](exercises/version_tag_demo.c)

```c
#include <stdio.h>
#include <stdlib.h>

#ifndef APP_VERSION
#define APP_VERSION "0.0.0-dev"
#endif

#ifndef GIT_COMMIT
#define GIT_COMMIT "non-specifie"
#endif

int main(void) {
    printf("Application : version_tag_demo\n");
    printf("Version     : %s\n", APP_VERSION);
    printf("Commit Git  : %s\n", GIT_COMMIT);
    return EXIT_SUCCESS;
}
```

### Compilation et exécution (depuis la racine du projet)

1. Sans surcharge (valeurs par défaut définies dans le code) :
```sh
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=address,undefined \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/07_git_and_github_for_c/exercises/version_tag_demo.c \
  -o ./version_tag_demo && ./version_tag_demo
```

2. Avec injection de la version et du commit Git à la compilation :
```sh
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=address,undefined \
  -DAPP_VERSION=\"1.0.0\" -DGIT_COMMIT=\"a1b2c3d\" \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/07_git_and_github_for_c/exercises/version_tag_demo.c \
  -o ./version_tag_demo_tag && ./version_tag_demo_tag
```

### Sorties réelles vérifiées

Sans surcharge :
```text
Application : version_tag_demo
Version     : 0.0.0-dev
Commit Git  : non-specifie
```

Avec `-DAPP_VERSION=\"1.0.0\" -DGIT_COMMIT=\"a1b2c3d\"` :
```text
Application : version_tag_demo
Version     : 1.0.0
Commit Git  : a1b2c3d
```

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| Faire `git add .` après avoir compilé dans le répertoire source | Ajoute accidentellement le binaire compilé et son dossier `.dSYM` dans le commit | Placer les artefacts dans `build/` (ignoré par `.gitignore`) et vérifier `git status` avant `git add` |
| Ajouter un motif dans `.gitignore` après avoir déjà commité le fichier | `.gitignore` n'ignore que les fichiers **non suivis** ; un binaire déjà suivi reste suivi | Retirer le fichier de l'index sans le supprimer du disque avec `git rm --cached <fichier>` |
| Oublier d'échapper les guillemets dans `-DAPP_VERSION=\"1.0.0\"` | Le shell consomme les guillemets doubles avant de passer l'argument à `cc`, provoquant une erreur de syntaxe C sur `1.0.0` | Échapper les guillemets (`-DAPP_VERSION=\"1.0.0\"` ou `-DAPP_VERSION='"1.0.0"'`) |
| Committer des clés SSH, jetons d'API ou fichiers `.env` | Une fuite dans l'historique Git (même supprimée dans un commit ultérieur) reste lisible dans l'historique | Ne jamais stocker de secrets dans un dépôt ; utiliser des variables d'environnement |
| Travailler en un seul commit géant « tout le projet » | Rend `git bisect`, les revues de code et le retour arrière presque inutilisables | Faire des commits petits, testés (0 warning) et focalisés sur une modification logique |

## 5. Vérification

### Questions de compréhension

1. Pourquoi `.gitignore` n'empêche-t-il pas Git de continuer à suivre un binaire qui a déjà été ajouté dans un commit précédent ? Quelle commande corrige ce problème ?
2. Quels artefacts spécifiques à macOS faut-il penser à ignorer dans un projet C compilé avec `-g` ?
3. Quel avantage apporte `#ifndef APP_VERSION` combiné à `-DAPP_VERSION=...` par rapport à une version codée en dur dans le fichier `.c` ?

### Mini-exercice pratique

Compilez `exercises/version_tag_demo.c` en injectant automatiquement le hash court du dernier commit de votre dépôt Git (ou `"local"` si aucun commit n'existe encore) grâce à une substitution de commande shell :
```sh
COMMIT="$(git rev-parse --short HEAD 2>/dev/null || echo local)"
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g \
  -DAPP_VERSION=\"0.1.0\" -DGIT_COMMIT="\"$COMMIT\"" \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/07_git_and_github_for_c/exercises/version_tag_demo.c \
  -o ./version_tag_demo && ./version_tag_demo
rm -rf ./version_tag_demo ./version_tag_demo.dSYM
```

## 6. À retenir

- Un dépôt Git pour le C versionne les sources, en-têtes, scripts de build, tests et fichiers de configuration (`.clang-format`, `.gitignore`), jamais les binaires, `.o`, `.a`/`.so`/`.dylib` ni `.dSYM/`.
- Compiler dans un répertoire dédié `build/` et vérifier `git status` avant chaque commit prévient la pollution du dépôt.
- Les macros surchargeables via `-D` permettent d'injecter proprement une version ou un hash de commit Git dans le binaire sans modifier les fichiers sources suivis.

## Références

- Scott Chacon & Ben Straub, *Pro Git* (2e éd.), chapitres 2 et 3 (`git-scm.com/book`).
- Git Documentation, *gitignore(5)* et *git-tag(1)* (`git-scm.com/docs`).
- GitHub, *github/gitignore — C.gitignore* (référence de motifs courants pour projets C).
- GCC Online Documentation, *Preprocessor Options (`-D`)* (`gcc.gnu.org/onlinedocs/gcc/Preprocessor-Options.html`).
