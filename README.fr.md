# libasm

[English](README.md) | Français

Une bibliothèque statique de fonctions C de chaînes et d'entrées-sorties réécrites en assembleur x86-64 (NASM, syntaxe Intel).

## Contexte

C'est un projet du cursus de l'école 42. Les fonctions sont dans `srcs/`, leurs prototypes sont dans `includes/libasm.h`, et `main.c` est un programme de test qui compare chaque fonction à son équivalent de la bibliothèque C.

## Fonctionnement

Chaque fonction est dans son propre fichier `.s` et suit la convention d'appel System V : les arguments arrivent dans `rdi`, `rsi` et `rdx`, et le résultat est renvoyé dans `rax`.

| Fonction    | Ce qu'elle fait                                                                                       |
| ----------- | ----------------------------------------------------------------------------------------------------- |
| `ft_strlen` | parcourt la chaîne octet par octet et compte jusqu'au zéro final                                      |
| `ft_strcmp` | compare octet par octet et renvoie la différence des premiers octets différents, lus comme non signés |
| `ft_write`  | effectue l'appel système Linux `write`                                                                |
| `ft_read`   | effectue l'appel système Linux `read`                                                                 |
| `ft_strcpy` | copie la chaîne source dans la destination, zéro final compris, et renvoie la destination |
| `ft_strdup` | obtient la longueur avec `ft_strlen`, alloue cette longueur plus un avec `malloc`, et copie avec `ft_strcpy` |

Quand un appel système renvoie une valeur négative, `ft_read` et `ft_write` prennent son opposé, obtiennent l'adresse de `errno` avec `__errno_location`, y écrivent le code d'erreur et placent -1 dans `rax`. Le code d'erreur est empilé pendant cet appel, ce qui le protège et aligne la pile sur 16 octets.

`ft_strdup` garde le pointeur source sur la pile pendant ses trois appels. Si `malloc` échoue, elle renvoie `NULL` sans rien copier.

## Dépendances

- Linux sur x86-64
- `nasm`
- `gcc`
- `make`
- `ar`

## Compilation et utilisation

```sh
make
```

Cette commande assemble les sources dans `objs/` et les archive dans `libasm.a`. `make clean` supprime les fichiers objets, `make fclean` supprime aussi la bibliothèque et le programme de test, et `make re` reconstruit la bibliothèque.

Pour utiliser la bibliothèque, il faut inclure `libasm.h` et lier avec `libasm.a`. Enregistrez ceci dans `demo.c` à la racine du dépôt :

```c
#include "libasm.h"

int main(void)
{
    const char *msg = "hello\n";

    ft_write(1, msg, ft_strlen(msg));
    return (ft_strcmp(msg, "hello\n"));
}
```

Ce programme affiche `hello` en utilisant `ft_strlen` pour la longueur, et se termine avec le code 0 car les deux chaînes sont égales.

```sh
gcc -Wall -Wextra -Werror -Iincludes demo.c -L. -lasm -o demo
./demo
```

Le Makefile a aussi une cible `test` qui compile `main.c` avec la bibliothèque. Le programme se lance depuis la racine du dépôt, car il lit `Makefile` pour tester `ft_read` :

```sh
make test
./test
```

Il affiche une ligne `[ OK ]` ou `[ KO ]` par vérification, puis un total, et se termine avec le code 1 si une vérification a échoué. Pour `ft_read` et `ft_write`, chaque cas exécute la fonction de la bibliothèque C puis celle en assembleur dans les mêmes conditions, et compare la valeur de retour et `errno`.

Les tests d'une fonction peuvent être retirés avec un flag `SKIP_` : `SKIP_STRLEN`, `SKIP_STRCMP`, `SKIP_STRCPY`, `SKIP_STRDUP`, `SKIP_WRITE` ou `SKIP_READ`. Il faut lancer `make fclean` avant, car `make` ne reconstruit pas `test` quand seuls les flags changent.

```sh
make fclean
make test SKIP="-DSKIP_WRITE -DSKIP_READ"
```

## À faire

- `test_write.txt` est encore suivi par git, bien qu'il soit listé dans `.gitignore` et que le programme de test ne le crée plus.
