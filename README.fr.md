# libasm

[English](README.md) | Français

Une bibliothèque statique de fonctions C de chaînes et d'entrées-sorties réécrites en assembleur x86-64 (NASM, syntaxe Intel).

## Contexte

C'est un projet du cursus de l'école 42. Les fonctions sont dans `srcs/`, les prototypes de `ft_strlen`, `ft_strcmp`, `ft_write` et `ft_read` sont dans `includes/libasm.h`, et `main.c` est un programme de test qui compare les résultats à des valeurs attendues ou à la bibliothèque C.

## Fonctionnement

Chaque fonction est dans son propre fichier `.asm` et suit la convention d'appel System V : les arguments arrivent dans `rdi`, `rsi` et `rdx`, et le résultat est renvoyé dans `rax`.

| Fonction    | Ce qu'elle fait aujourd'hui                                                                           |
| ----------- | ----------------------------------------------------------------------------------------------------- |
| `ft_strlen` | parcourt la chaîne octet par octet et compte jusqu'au zéro final                                      |
| `ft_strcmp` | compare octet par octet et renvoie la différence des premiers octets différents, lus comme non signés |
| `ft_write`  | effectue l'appel système Linux `write`                                                                |
| `ft_read`   | effectue l'appel système Linux `read`                                                                 |
| `ft_strcpy` | est un squelette : elle rend la main sans rien copier                                                 |

Quand un appel système renvoie une valeur négative, `ft_read` et `ft_write` prennent son opposé, obtiennent l'adresse de `errno` avec `__errno_location`, y écrivent le code d'erreur et placent -1 dans `rax`. Dans `ft_write`, cette branche d'erreur n'a pas d'instruction `ret` après cette étape.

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

Le Makefile a aussi une cible `test` qui compile `main.c` avec la bibliothèque. Elle ne compile pas actuellement : `main.c` appelle `ft_strcpy` et `ft_strdup`, que `libasm.h` ne déclare pas. `ft_strdup` n'a pas non plus de fichier source.

```sh
make test
```

## À faire

- `srcs/ft_strcpy.asm` : le corps est vide. `ft_strdup` n'a pas de fichier source. Leurs prototypes sont commentés dans `includes/libasm.h:19-20`.
- `srcs/ft_write.asm:17` : la branche d'erreur n'a pas de `ret`.
- `srcs/ft_strlen.asm:6` : `call .loop` devrait être un saut ; `ret` s'exécute actuellement deux fois.
- `srcs/ft_read.asm:15-17`, `srcs/ft_write.asm:14-16` : le code d'erreur est gardé dans `rdi` pendant le `call` à `__errno_location`, qui peut l'écraser, et la pile n'est pas alignée sur 16 octets avant cet appel.
