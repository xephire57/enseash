# EnseaSH : compte rendu du TP Programmation Système

Auteurs : Flavien NOEL et Matteo FORBICE

`enseash` est un petit projet de réalisation d'un shell personnalisé écrit en C. Il lance les commandes tapées par l'utilisateur et affiche dans le prompt leur code de sortie ou du signal qui les a tuées ainsi que leur temps d'exécution.

## Organisation

Ce projet est organisé en 2 répertoires:
- Le répertoire `Src` qui contient tout le code du shell : `main.c` (point d'entrée), `command.c` (lecture et exécution des commandes), `display.c` (gestion des affichages) et `redirection.c` (les redirections `<` et `>`).
- Le répertoire `Inc` qui contient les fichiers d'en-tête correspondants dans lesquelles on déclare les fonctions et les constantes.

## Fonctionnement

La fonction de départ `main` lance le shell en affichant le premier prompt et lançant la boucle infini qui lira et exécutera les commandes qu'on entrera.

La boucle lit d'abord une ligne avec `read`, démarre le chronomètre, puis découpe la ligne de commande avec `strtok` (avec pour séparateur : l'espace) pour remplir un tableau `argv` terminé par `NULL`.

Le shell fait ensuite un `fork`. Le fils applique les redirections puis appelle `execvp` (qui remplace le fils par la commande). Le père attend avec `wait`, arrête le chronomètre et affiche le prompt lorsque le fils s'est terminé.

Le prompt fourni le code d'arrêt ou du signal d'interruption en retour de la fin du processus fils ainsi que le temps d'exécution du dernier processus. Le code est donné par `wait` et est décodé avec `WIFEXITED` / `WEXITSTATUS` (si le fils a fini son exécution normale) ou `WIFSIGNALED` / `WTERMSIG` (si le fils a tué par un signal). Le texte est alors préparé avec `snprintf` puis envoyé avec la fonction d'affichage `display`.

Pour les redirections, le processus fils ouvre le fichier avec `open`, le branche sur l'entrée ou la sortie standard avec `dup2`, puis retire le symbole et le nom du fichier de `argv`. La commande reçoit ainsi seulement ses vrais arguments.

## Détail des fonctions par fichier

### `main.c`
* **`main`** : Affiche le message d'accueil puis lance la boucle principale via `command()`. La boucle de `command()` ne se terminant jamais, le `return EXIT_SUCCESS` n'est jamais atteint et le programme s'arrête donc via l'appelle de la fonction `exit` ou à l'aide du raccourci `<ctrl>+d`.

### `display.c`
* **`display(char*)`** : Affiche une chaîne de caractères sur la sortie standard avec `write`.
* **`display_welcome_prompt()`** : Affiche le message d'accueil puis le premier prompt.
* **`display_first_prompt()`** : Affiche le prompt `enseash % `.
* **`display_second_prompt(int wait_status)`** : Affiche le prompt `enseash % ` en y ajoutant le code de sortie ou du signal d'interruption.
* **`display_third_prompt(int wait_status, struct timespec start)`** : Affiche le prompt `enseash % ` en y ajoutant le code de sortie ou du signal d'interruption mais aussi le temps d'exécution du dernier processus.

### `command.c`
* **`read_command_line(char*)`** : Lit une ligne sur l'entrée standard et enlève le `\n` final. Si l'utilisateur fait `<ctrl>+d`, elle affiche le message de fin du shell et quitte le programme.
* **`execute_command_line(char* buff_command)`** : exécute une commande sans argument avec `execlp`. Affiche le message de fin du shell et quitte le programme si la commande `exit` est exécutée.
* **`execute_command_line_with_arg(char* argv[], int* wait_status, struct timespec start)`** : exécute les commande sans ou avec arguments grâce à `execvp` et gère les redirections. La commande `exit` permet encore de fermer le shell
  * *Remarque :* Les commandes sont toujours exécutées dans le fils après un `fork` qui est assuré d'être éliminer. Cela s'explique par le fait que le processus qui exécute `execvp` ou `execlp` est remplacé par l'exécution de la commande dans un terminal, ce qui signifie que le processus se termine. 
* **`command()`** : Boucle principale (REPL) qui lance la lecture puis l'exécution de la commande après l'avoir découpée.

### `redirection.c`
* **`redirection(char* argv[])`** : Fonction qui gère la redirection d'une entrée ou d'une sortie dans le shell.
  * Pour `<`, ouvre le fichier suivant en lecture et le branche sur l'entrée standard avec `dup2` pour utiliser ses données.
  * Pour `>`, ouvre le fichier suivant en écriture (créé s'il n'existe pas, vidé sinon) et le branche sur la sortie standard pour y imprimer le résultat de la commande. 
  * Une fois la redirection effectué, on retire le symbole et le nom de fichier de `argv` afin de conserver uniquement la commande à exécuter.

*Remarque : Les fonctions `display_first_prompt`, `display_second_prompt` et `execute_command_line` sont des codes qui ne sont plus utilisées mais conservées dans le code car ils ont été utiles aux développement des fonctions utilisées actuellement.*

## Difficultés rencontrées

- **Découpage de la ligne de commande en arguments** : il ne s'agit ici pas d'une difficulté bloquante en soi, mais nous avons dû prendre un peu de temps pour bien comprendre comment découper une chaîne en plusieurs arguments et donc nous renseigner sur le fonctionnement exact de `strtok` et le format attendu par `execvp`.
- **Les redirections (`<` et `>`)** : cette partie a été plus délicate à mettre en place, notamment pour comprendre comment rediriger les descripteurs de fichiers avec `open` et `dup2` et gérer le décalage dans `argv` (sinon `execvp` recevait aussi les symboles `<` et `>` et le nom du fichier). Nous nous sommes appuyés sur un modèle trouvé en ligne pour bien saisir le mécanisme, ce qui nous a ensuite permis de le modifier et de l'adapter à la structure de notre shell.
- **Git** : nous avions commité par erreur des fichiers temporaires de `vim` (`.swp`). Le `git pull --rebase` a donc provoqué un conflit sur ces fichiers et nous avons pris un peu de temps à réglé ce problème en utilisant `git rm` et puis nous en avons profité pour ajouté `*.swp` au `.gitignore` pour éviter de répéter ce problème.

## Aspect personnel

Ce projet nous a donc permis de bien comprendre comment fonctionnent fork, exec et wait et leur importance pour le bon fonctionnement d'un shell qui doit utiliser des fils pour exécuter les commandes sans stopper le shell.

On a aussi vu comment récupérer proprement la fin d'un processus (code de retour ou signal d'interruption) avec WIFEXITED / WEXITSTATUS et WIFSIGNALED / WTERMSIG.

De plus, on a appris à utiliser read et write directement sur les entrées et sorties standards plutôt que printf, et à rediriger ces entrées et sorties à l'aide de la fonction dup2.

On a par ailleurs découvert comment découper efficacement des chaînes en C à l'aide de la fonction strtok

Enfin, ce TP nous a également permis de nous entraîner avec l'outil Git et, plus particulièrement, à configurer un fichier .gitignore pour éviter d'envoyer des fichiers temporaires (comme les .swp de vim) et à résoudre des conflits lors d'un git pull --rebase mal réalisé.
