# my_printf

Réimplémentation simplifiée de `printf` en C utilisant `write`, `malloc`, `free` et `stdarg.h`, avec un mode interactif intégré dans `main()` pour tester manuellement chaque cas.

## Spécificateurs supportés

| Spécificateur | Description |
| --- | --- |
| `%d` / `%i` | Entier signé en décimal |
| `%o` | Entier non signé en octal |
| `%u` | Entier non signé en décimal |
| `%x` | Entier non signé en hexadécimal (minuscules) |
| `%c` | Caractère (`unsigned char`, écrit aussi `\0`) |
| `%s` | Chaîne de caractères (`(null)` si `NULL`) |
| `%p` | Pointeur en hexadécimal (`0x0` si `NULL`) |
| `%%` | Caractère `%` littéral |

## Compilation

```bash
gcc -Wall -Wextra -Werror my_printf.c -o my_printf
```

Sous Linux/macOS, pour vérifier l'absence de fuites mémoire :

```bash
gcc -Wall -Wextra -Werror -g3 -fsanitize=address my_printf.c -o my_printf
```

## Utilisation interactive

Lancez le programme puis tapez une commande par ligne (`q` pour quitter) :

```bash
./my_printf
```

Exemples d'entrées et sorties attendues :

- `%d 0` → `0`
- `%d -42` → `-42`
- `%d -2147483648` → `-2147483648`
- `%u -1` → `4294967295`
- `%x -1` → `ffffffff`
- `%o 0` → `0`
- `%c 65` → `A`
- `%s world` → `world`
- `%s NULL` → `(null)`
- `%p NULL` → `0x0`
- `%%` → `%`
- `no format here` → `no format here`
