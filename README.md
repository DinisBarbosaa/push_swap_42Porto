*This project has been created as part of the 42 curriculum by [Dinis Barbosa, Vicente araujo].*

# push_swap

## Description

`push_swap` sorts a stack of integers using only a second stack and a fixed set
of 11 instructions. The program does not print the sorted numbers: it prints
the **list of instructions** that sorts them, one per line. The goal is to
produce that list with as few instructions as possible.

- Stack `a` starts with all the numbers (the first argument on top).
- Stack `b` starts empty and is only a working area.
- At the end, `a` must be sorted in ascending order (smallest on top) and `b` empty.

### The instructions

| Instruction | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the first two elements of `a` / `b` / both |
| `pa` | move the top of `b` onto `a` |
| `pb` | move the top of `a` onto `b` |
| `ra` / `rb` / `rr` | rotate up: the top becomes the bottom (`a` / `b` / both) |
| `rra` / `rrb` / `rrr` | rotate down: the bottom becomes the top (`a` / `b` / both) |

`ss`, `rr` and `rrr` count as **one** instruction.

## Instructions (build and run)

```sh
make            # builds ./push_swap
./push_swap 3 1 2
./push_swap "3 1 2"
./push_swap -v 5 4 3 2 1     # flags go before the numbers
make clean | make fclean | make re
```

Behaviour:

- No numbers, one number, or an already sorted list: prints nothing.
- Invalid input prints `Error` on the standard error and exits with status 1.
  Invalid means: a non-integer (`12a`, `-`, `1.5`, empty string), a value outside
  the range of `int`, a duplicate (`1 +1` is a duplicate), or an unknown flag.
- Numbers can be given as separate arguments, inside one quoted string, or mixed.

Check the result with the school checker:

```sh
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
./push_swap $ARG | wc -l          # number of instructions
```

## Project structure

```
push_swap/
├── Makefile
├── push_swap.h          structs, constants, prototypes
├── main.c               parse -> check -> sort -> free
├── parsing/
│   ├── parse_flags.c    reads the flags, returns where the numbers start
│   ├── parse_args.c     splits, validates and stores each number
│   ├── parse_utils.c    ft_isdigit, ft_strlen, ft_strcmp, ft_strlcpy, ft_atol
│   ├── ft_split.c       splits one argument into words
│   └── error_exit.c     free_split and error_exit (frees, prints Error, exits)
├── stack/
│   ├── stack_utils.c    init, new node, add to the bottom, free
│   └── stack_check.c    has_duplicate, is_sorted
├── operations/
│   ├── swap.c push.c rotate.c reverse_rotate.c   raw moves (no output)
│   └── ops_swap.c ops_push.c ops_rotate.c ops_reverse.c
│                        the 11 instructions: move + print
└── sorting/
    ├── sort.c           sort_stack: chooses what to run
    ├── sort_small.c     2, 3, 4 and 5 numbers
    └── small_utils.c    max_value, min_position, bring_min_to_top
```

### Design choices

- **Doubly linked list** with `top`, `bottom` and `size` per stack, so that
  push, swap, rotate and reverse rotate are all O(1).
- **Two layers of operations.** The raw functions only move nodes. The
  instruction functions (`sa`, `pb`, ...) call them and print the name. This is
  what lets `ss`, `rr` and `rrr` print a single line instead of two.
- **Parsing is a filter.** Every argument is checked (format, `int` range,
  duplicates) before being stored, so the sorting code can trust its input.
  `ft_atol` stops as soon as the value is too big, so it never overflows.
- **Any error frees everything** already allocated before exiting.

## Algorithms

### 2, 3, 4 and 5 numbers (implemented)

- **2 numbers:** `sa` if they are in the wrong order.
- **3 numbers:** find the largest. If it is on top, `ra`; if it is in the
  middle, `rra`; then `sa` if the first two are still in the wrong order.
  At most 2 instructions.
- **4 and 5 numbers:** repeatedly bring the smallest number to the top of `a`
  (using `ra` or `rra`, whichever is shorter) and `pb` it, until 3 are left.
  Sort those 3, then `pa` everything back. At most 10 instructions for 5 numbers
  (tested on every permutation).

### More than 5 numbers

> TODO: describe each algorithm that is implemented, why it was chosen, and its
> measured cost (number of instructions for 100 and 500 random numbers).

## Testing

- Every permutation of 1 to 5 numbers was simulated and verified (`a` sorted,
  `b` empty).
- Built with `-fsanitize=address,undefined` to look for memory errors and leaks.
- `norminette` on all files.
- Measure 100 and 500 random numbers:
  `ARG=$(shuf -i 1-1000 -n 100 | tr '\n' ' '); ./push_swap $ARG | wc -l`

## Resources

> Francinette /
> Youtube videos /
> Github
## Use of AI

> AI was used to explain various concepts.
> Verification of code was aided by claude
> AI also made the README.ms and the makefile