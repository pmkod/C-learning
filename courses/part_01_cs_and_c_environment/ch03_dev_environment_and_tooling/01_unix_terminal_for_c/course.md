# 3.1. Terminal Unix (Linux/macOS) et commandes essentielles pour le développeur C

- **Partie** : Partie 1 — Fondamentaux de l'informatique et environnement C
- **Chapitre** : Chapitre 3 — Environnement de développement et outillage de base
- **Point du sommaire** : `3.1.` Terminal Unix (Linux/macOS) et commandes essentielles pour le développeur C

---

## 1. Intuition

En langage C, la compilation, l'exécution des tests, le débogage et l'analyse mémoire reposent directement sur des outils en ligne de commande (`cc`, `make`, `lldb`/`gdb`, `git`). Un programme C lancé depuis un terminal reçoit ses arguments (`argc`, `argv`), lit et écrit sur trois flux standard (`stdin`, `stdout`, `stderr`) et renvoie au système d'exploitation un code de retour numérique (`0` en cas de succès, non nul en cas d'échec). Maîtriser le shell Unix (`bash` sous Linux, `zsh` par défaut sous macOS) permet donc d'automatiser la chaîne de build, d'inspecter les binaires et de diagnostiquer rapidement les échecs d'exécution.

## 2. Explication structurée

### 2.1. Shell, répertoire courant et chemins

Le shell est un processus qui lit vos commandes, localise l'exécutable correspondant dans la variable d'environnement `PATH` (liste de répertoires séparés par `:`), puis lance un processus enfant via les appels système `fork`/`exec`.

- **Chemin absolu** : commence par `/` (ex. `/usr/bin/cc`).
- **Chemin relatif** : résolu à partir du répertoire courant (`pwd`), avec `.` (répertoire actuel) et `..` (répertoire parent).
- **Exécution locale** : par sécurité, le répertoire courant `.` n'est pas dans `PATH` ; un binaire compilé localement doit donc être lancé par `./programme`.

### 2.2. Commandes essentielles pour développer en C

| Catégorie | Commandes clés | Rôle concret dans un projet C |
| :--- | :--- | :--- |
| Navigation & fichiers | `pwd`, `cd`, `ls -la`, `mkdir -p`, `cp`, `mv`, `rm -rf` | Se déplacer, vérifier les permissions et nettoyer les artefacts de build |
| Inspection de texte | `cat`, `less`, `head`, `tail`, `wc -l`, `grep -rn` | Lire des logs, compter des lignes, rechercher un symbole dans les `.c`/`.h` |
| Recherche & outils | `find`, `which`, `command -v`, `man` | Localiser des fichiers, vérifier quel compilateur est invoqué, consulter les pages `man` |
| Inspection binaire | `file`, `nm`, `otool -L` (macOS) / `ldd` (Linux) | Identifier l'architecture d'un exécutable, ses symboles et ses bibliothèques dynamiques |
| Droits & processus | `chmod +x`, `ps`, `kill`, `time` | Rendre un script exécutable, arrêter un programme bloqué, mesurer le temps d'exécution |

### 2.3. Flux standard, redirections, tubes (*pipes*) et code de retour

Tout processus Unix démarre avec trois descripteurs de fichiers ouverts :

```text
Descripteur 0 : stdin   (entrée standard, clavier par défaut)
Descripteur 1 : stdout  (sortie standard, résultats normaux)
Descripteur 2 : stderr  (sortie d'erreur, diagnostics et messages d'échec)
```

- `cmd > out.txt` : redirige `stdout` vers `out.txt` (écrase le fichier ; `>>` ajoute à la fin).
- `cmd 2> err.txt` : redirige uniquement `stderr` vers `err.txt`.
- `cmd > all.txt 2>&1` : regroupe `stdout` et `stderr` dans un même fichier.
- `cmd1 | cmd2` : connecte `stdout` de `cmd1` à `stdin` de `cmd2` (sans capturer `stderr` par défaut).
- `echo $?` : affiche le code de retour (0 à 255) de la dernière commande exécutée.
- `cmd1 && cmd2` : n'exécute `cmd2` que si `cmd1` retourne `0` (très utilisé pour `cc ... && ./programme`).

### 2.4. Différences notables macOS vs Linux

| Aspect | Linux | macOS |
| :--- | :--- | :--- |
| Shell interactif par défaut | `bash` (souvent `dash` pour `/bin/sh`) | `zsh` (depuis macOS Catalina) |
| Utilitaires de base (`ls`, `sed`, `grep`) | GNU coreutils (options longues `--...`) | Utilitaires BSD (certaines options diffèrent, ex. `sed -i ''`) |
| Pages `man` (C & POSIX) | Paquet `manpages-dev` à installer si absent | Incluses avec Xcode Command Line Tools (`man 3 printf`) |
| Dépendances dynamiques d'un binaire | `ldd ./binaire` | `otool -L ./binaire` |

## 3. Pratique / Code

Fichier source : [`exercises/exit_status_demo.c`](exercises/exit_status_demo.c)

```c
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2 || argv[1][0] == '\0') {
        fprintf(stderr, "Erreur : un argument non vide est requis.\n");
        fprintf(stderr, "Usage  : %s <identifiant>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("Statut      : OK\n");
    printf("Identifiant : %s\n", argv[1]);
    return EXIT_SUCCESS;
}
```

### Compilation et exécution (depuis la racine du projet)

```sh
cc -std=c17 -Wall -Wextra -Werror -Wpedantic -g -fsanitize=address,undefined \
  courses/part_01_cs_and_c_environment/ch03_dev_environment_and_tooling/01_unix_terminal_for_c/exercises/exit_status_demo.c \
  -o ./exit_status_demo

./exit_status_demo capteur_01
echo "Code de retour : $?"

./exit_status_demo
echo "Code de retour : $?"
```

### Sortie réelle vérifiée

```text
Statut      : OK
Identifiant : capteur_01
Code de retour : 0
Erreur : un argument non vide est requis.
Usage  : ./exit_status_demo <identifiant>
Code de retour : 1
```

Vous pouvez ensuite vérifier la séparation entre `stdout` et `stderr` :
- `./exit_status_demo capteur_01 > resultat.txt` écrit les deux lignes `Statut`/`Identifiant` dans `resultat.txt`.
- `./exit_status_demo 2> erreur.txt` capture les messages d'erreur dans `erreur.txt` sans polluer `stdout`.
- `./exit_status_demo capteur_01 | grep Identifiant` filtre uniquement la ligne utile.

## 4. Pièges courants, comportements indéfinis et compromis

| Piège courant | Pourquoi c'est un problème | Bon réflexe d'ingénieur |
| :--- | :--- | :--- |
| Écrire les erreurs sur `stdout` avec `printf` | Les messages d'erreur se mélangent aux données dans un pipe (`\|`) ou une redirection (`>`) | Envoyer les erreurs sur `stderr` avec `fprintf(stderr, ...)` |
| Enchaîner `cc main.c -o app ; ./app` avec `;` | En cas d'erreur de compilation, `;` exécute quand même l'ancien binaire `./app` | Utiliser `&&` (`cc ... && ./app`) pour stopper dès qu'une étape échoue |
| Espaces non protégés dans un chemin de dossier | Le shell découpe l'argument en plusieurs mots (`C` et `learning`) | Entourer systématiquement les chemins de guillemets doubles (`"$chemin"`) |
| Retourner `0` même après une erreur | Les scripts shell, `Makefile` et pipelines CI croient que la commande a réussi | Retourner `EXIT_FAILURE` (non nul) sur tout chemin d'erreur |
| Exécuter `rm -rf` sur une variable potentiellement vide | Un chemin mal formé peut effacer le mauvais répertoire de façon irréversible | Vérifier le chemin avant suppression ou cibler explicitement `./binaire` |

## 5. Vérification

### Questions de compréhension

1. Quelle différence existe-t-il entre `cmd1 ; cmd2` et `cmd1 && cmd2` lors de la compilation suivie de l'exécution d'un binaire ?
2. Pourquoi la commande `./exit_status_demo | wc -l` affiche-t-elle `0` tout en affichant quand même le message d'erreur dans le terminal ?
3. Pourquoi doit-on écrire `./exit_status_demo` et non simplement `exit_status_demo` pour lancer un programme compilé dans le répertoire courant ?

### Mini-exercice pratique

1. Compilez `exit_status_demo.c`, puis exécutez-le avec une chaîne vide (`./exit_status_demo ""`) et vérifiez `$?`.
2. Redirigez séparément `stdout` vers `out.log` et `stderr` vers `err.log` dans une même commande, vérifiez le contenu des deux fichiers, puis supprimez le binaire et les fichiers `.log`.

## 6. À retenir

- Tout programme C dans un environnement Unix interagit avec le shell via `argc`/`argv`, les flux `stdin` (0), `stdout` (1), `stderr` (2) et un code de retour (`$?`).
- Les erreurs doivent être écrites sur `stderr` et accompagnées d'un code de retour non nul (`EXIT_FAILURE`).
- L'opérateur `&&` garantit qu'une exécution ou un test ne démarre que si la compilation précédente a retourné `0`.
- Sur macOS et Linux, le modèle POSIX est commun, mais le shell par défaut (`zsh` vs `bash`) et certains utilitaires (BSD vs GNU) présentent des différences d'options à connaître.

## Références

- IEEE Std 1003.1 (POSIX.1-2017), *Shell Command Language* et *Standard I/O Streams*.
- Michael Kerrisk, *The Linux Programming Interface*, chapitres 2 et 4 (processus et descripteurs de fichiers).
- Pages `man` système : `man sh`, `man zsh`, `man 3 exit`, `man 3 fprintf`.
