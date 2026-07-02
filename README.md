# 42sh

`42sh` est une implementation en C d'un shell Unix inspire de `tcsh`, realisee dans le cadre du projet EPITECH `G-PSU-200-LIL-2-1-42sh`.

Le programme lance une boucle interactive capable d'executer des commandes systeme, de gerer des builtins, des redirections, des pipes, l'historique, les alias et une partie du job control.

## Fonctionnalites

- Execution de commandes via le `PATH` ou avec un chemin absolu.
- Builtins principaux :
  - `cd`
  - `env`
  - `setenv`
  - `unsetenv`
  - `alias`
  - `unalias`
  - `history`
  - `bg`
  - `fg`
  - `hangman`
- Separateurs de commandes avec `;`.
- Pipes simples et multiples avec `|`.
- Redirections de sortie.
- Execution en arriere-plan avec `&`.
- Gestion basique des jobs suspendus et relances.
- Historique persistant dans `.history`.
- Expansion de variables d'environnement avec `$VARIABLE`.
- Gestion des quotes et des caracteres echappes.
- Substitution d'historique avec `!`.
- Backticks.
- Auto-completion.
- Mini-jeu `hangman` utilisant le fichier `dictionnaire`.

## Prerequis

- Un environnement Unix/Linux.
- `make`.
- `epiclang`, utilise comme compilateur dans le `Makefile`.
- `criterion` et `llvm-cov` pour lancer les tests unitaires avec couverture.

## Compilation

```sh
make
```

La compilation genere l'executable :

```sh
./42sh
```

## Utilisation

Lancer le shell en mode interactif :

```sh
./42sh
```

Exemples de commandes supportees :

```sh
echo hello
ls -la | grep .c
echo saved > output.txt
cd /tmp ; pwd
setenv PROJECT 42sh
echo $PROJECT
alias ll ls -la
ll
history
sleep 10 &
fg
```

Le shell peut aussi lire des commandes depuis l'entree standard :

```sh
echo "echo hello" | ./42sh
```

## Tests

Lancer la suite de tests Criterion :

```sh
make tests_run
```

Cette cible compile `unit_tests`, execute les tests, puis affiche des statistiques de couverture avec `llvm-cov gcov`.

## Nettoyage

Supprimer les fichiers objets et les fichiers de couverture :

```sh
make clean
```

Supprimer aussi les executables :

```sh
make fclean
```

Recompiler depuis un etat propre :

```sh
make re
```

## Structure du projet

```text
.
├── include/          # Headers du shell et structures principales
├── lib/my/           # Bibliotheque C maison
├── src/              # Implementation du shell
│   └── hm/           # Module hangman
├── test/             # Tests unitaires Criterion
├── dictionnaire      # Mots utilises par hangman
├── main.c            # Point d'entree et boucle principale
└── Makefile          # Compilation, tests et nettoyage
```

## Code de retour

- `0` : execution terminee sans erreur.
- `1` : erreur d'execution ou commande invalide.
- `84` : erreur d'utilisation du programme, par exemple si des arguments sont passes a `42sh`.

## Auteurs

Projet EPITECH - `G-PSU-200-LIL-2-1-42sh-6`.
