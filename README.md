*This project has been created as part of the 42 curriculum by dinbarbo, vicarauj.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a fixed
set of 11 instructions. The program does not print the sorted numbers: it prints
the **list of instructions** that sorts them, one per line, on the standard
output. The goal is to produce that list with as few instructions as possible.

- Stack `a` starts with all the numbers (the first argument is the top).
- Stack `b` starts empty and is only a working area.
- At the end, `a` is sorted in ascending order (smallest on top) and `b` is empty.

The project implements **four strategies** and a **disorder metric** that lets
the program pick the right strategy for each input.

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
make                    # builds ./push_swap
make clean               # remove object files
make fclean              # remove object files and ./push_swap
make re                  # clean rebuild
```

```sh
./push_swap [strategy] [--bench] <numbers...>
```

| Option | Meaning |
|---|---|
| `--simple` | forces the simple strategy, O(n²) |
| `--medium` | forces the medium strategy, O(n√n) |
| `--complex` | forces the complex strategy, O(n log n) |
| `--adaptive` | picks a strategy from the disorder (this is the default) |
| `--bench` | prints a report on the standard error, after sorting |

The options go **before** the numbers. If several strategy options are given, the
last one wins. The numbers can be separate arguments, one quoted string, or both:

```sh
./push_swap 3 1 2
./push_swap "3 1 2"
./push_swap --complex 5 4 3 2 1
```

Behaviour:

- No arguments, no numbers, or an already sorted list: nothing is printed.
- Invalid input prints `Error` followed by a newline on the **standard error**
  and exits with status 1. Invalid means: a value that is not an integer
  (`12a`, `-`, `1.5`, empty string), a value outside the range of `int`, a
  duplicate, or an unknown option.

### Checking the result

```sh
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG     # OK
./push_swap $ARG | wc -l                                         # instructions
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' '); ./push_swap $ARG | wc -l
```

### Benchmark mode

`--bench` writes to `stderr`, so the instructions on `stdout` can still be piped
into the checker:

```sh
$ ./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt | ./checker_linux 4 67 3 87 23
OK
$ cat bench.txt
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n sqrt(n))
[bench] total_ops: 9
[bench] sa: 0 sb: 0 ss: 0 pa: 2 pb: 2
[bench] ra: 4 rb: 0 rr: 0 rra: 1 rrb: 0 rrr: 0
```

It shows the disorder (percentage with two decimals), the strategy and its
complexity class, the total number of instructions and the count of each one.

## Project structure

```
push_swap/
├── Makefile
├── push_swap.h          structs, constants, prototypes
├── main.c               flags -> parse -> disorder -> sort -> bench -> free
├── parsing/
│   ├── parse_flags.c    reads the options, returns where the numbers start
│   ├── parse_args.c     splits, validates and stores each number
│   ├── parse_utils.c    ft_isdigit, ft_strlen, ft_strcmp
│   ├── ft_atol.c        string to long, with overflow protection
│   ├── ft_split.c       splits one argument into words (and free_split)
│   └── error_exit.c     frees everything, prints Error, exits
├── stack/
│   ├── stack_utils.c    init, new node, add to the bottom, free
│   └── stack_check.c    has_duplicate, is_sorted
├── operations/
│   ├── swap.c push.c rotate.c reverse_rotate.c   raw moves (no output)
│   └── ops_swap.c ops_push.c ops_rotate.c ops_reverse.c
│                        the 11 instructions: move + count + print
├── sorting/
│   ├── disorder.c       compute_disorder
│   ├── simple_sort.c    simple strategy
│   ├── medium_sort.c    medium strategy
│   ├── complex_sort.c   complex strategy
│   ├── adaptive.c       adaptive strategy (chooses by disorder)
│   └── run_sort.c       runs the strategy selected by the options
└── bench/
    ├── bench.c          prints the benchmark report
    └── bench_utils.c    write-based printing helpers
```

Each stack is a doubly linked list with a pointer to the top and to the bottom,
so every instruction is O(1). Each stack also counts how many times it executed
each instruction, which is what `--bench` reports.

## Algorithms

Below, **n** is the number of values and every cost is measured in **number of
push_swap instructions generated**, as the subject requires.

### Disorder metric

```
disorder = mistakes / total_pairs
```

A *mistake* is a pair `(i, j)` with `i < j` and `a[i] > a[j]`. `total_pairs` is
`n(n-1)/2`. It goes from `0` (sorted) to `1` (reversed). It is computed once,
**before** any move, in O(n²) time (this is plain computation, not instructions).
For a uniformly random list the expected value is `0.5`, because each pair is
in the wrong order with probability 1/2.

### Simple strategy, O(n²) (`--simple`)

Selection sort with a second stack (`sorting/simple_sort.c`).

1. While `a` has more than 3 elements, find the smallest one, bring it to the top
   with `ra` or `rra` (whichever is shorter) and `pb` it.
2. Sort the remaining 3 elements of `a` with at most 2 instructions.
3. `pa` everything back. The elements in `b` were pushed from the smallest to the
   largest, so the largest comes out first and `a` ends up sorted.

*Cost:* each of the n−3 extractions needs at most n/2 rotations, so the total is
at most about n²/2 + 2n = O(n²). *Space:* O(1) extra.

It handles 2 to 5 elements with no special case (at most 10 instructions for 5).

### Medium strategy, O(n√n) (`--medium`)

Range-based chunks (`sorting/medium_sort.c`). Every value has a *rank*: how many
values are smaller than it. The width of the window is `w = 1.5 · ⌈√n⌉`.

1. **Push phase.** Keep a counter `i` of how many values were already pushed. Look
   at the top of `a`:
   - rank `<= i`: `pb` and `rb` (a small value goes to the bottom of `b`);
   - rank `<= i + w`: `pb` (a value in the window stays on top of `b`);
   - otherwise `ra`.
2. **Pull phase.** While `b` is not empty, bring its largest value to the top using
   `rb` or `rrb` (the shorter way) and `pa`. `a` grows from the largest value to
   the smallest, so it ends sorted.

*Cost:* in one full rotation of `a` the window lets us push about `w` values, so
the push phase needs about `n / w` rotations of at most `n` instructions each:
O(n²/w) = O(n√n). In the pull phase, the largest value in `b` is never farther than
about `w` positions from either end, so each `pa` costs O(w): O(n·w) = O(n√n).
*Space:* O(1) extra.

The implementation uses a width of `⌈1.5·⌈√n⌉⌉`, computed from the current input
size. This keeps the window proportional to `√n`: the push phase scans at most
O(n²/w) positions across its windows, and restoring the largest remaining value
costs O(w) rotations per item. With `w = Θ(√n)`, both phases use O(n√n)
Push_swap instructions. Rank lookups add CPU work but do not emit operations, which
is the complexity model required by the subject. The corresponding widths are 15
for 100 values and 35 for 500 values.

### Complex strategy, O(n log n) (`--complex`)

LSD radix sort in base 2 over the ranks (`sorting/complex_sort.c`).

1. Replace every value by its rank (`0 .. n-1`). This only changes a field in the
   node, no instruction is used.
2. For each bit from the least to the most significant, go through all of `a`: if
   the bit is `1`, `ra`; if it is `0`, `pb`. Then `pa` everything back.

*Cost:* there are ⌈log₂ n⌉ bits, and each pass costs at most 2n instructions
(n × `ra`/`pb`, then up to n × `pa`): O(n log n). The cost depends only on `n`,
not on the order of the input. *Space:* O(1) extra (the rank is stored in the node).

### Adaptive strategy (`--adaptive`, default)

The strategy is picked from the disorder measured at the start:

For inputs of at most five values, adaptive mode uses the simple sorter regardless
of disorder. This avoids radix overhead on tiny stacks; the fixed-size exception
does not change the asymptotic complexity targets.

| Disorder | Method | Class |
|---|---|---|
| `< 0.2` | simple (selection) | O(n²) |
| `0.2 <= d < 0.5` | medium (range chunks) | O(n√n) |
| `>= 0.5` | complex (radix) | O(n log n) |

The limits come from the subject. Our reasoning for the techniques:

- **Almost sorted (`< 0.2`)**: the minimum is usually close to the top, so the
  selection sort needs few rotations and it does not pay to move everything to `b`
  the way the other methods do. For example, 500 numbers with 0.10% disorder were
  sorted in about 1150 instructions.
- **Partly sorted (`0.2` to `0.5`)**: the chunk method pushes values in windows of
  rank, so it benefits from structure that is already there and needs far fewer
  instructions than radix.
- **Close to random or reversed (`>= 0.5`)**: a random list has disorder around 0.5,
  where nothing is gained from the existing order. Radix has a cost fixed by `n`
  (at most `2n·⌈log₂ n⌉`), so it is the safe choice and respects the O(n log n)
  target.

The adaptive strategy adds only the O(n²) computation of the disorder (no
instructions), so its complexity in instructions is that of the regime it picks.
In the benchmark, `--bench` shows `Adaptive / <class>` with the class of the method
that was actually used.

### Measured results

Random lists, every output checked by a simulator (stack `a` sorted, `b` empty):

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| `--simple` | about 1400 to 1550 | about 32 000 to 34 000 |
| `--medium` | about 580 (max 620) | about 5070 (max 5170) |
| `--complex` | 1084 | 6784 |
| `--adaptive` | about 850 (551 to 1084) | about 5800 (4900 to 6784) |

Requirements of the subject: for 100 numbers, less than 2000 (pass), 1500 (good) and
700 (excellent); for 500 numbers, less than 12 000, 8000 and 5500. The simple
strategy does not meet the 500 limit, which is expected for O(n²) and is why the
default strategy never picks it for a random list.

All permutations of 1 to 6 numbers were also checked.

## Testing

- Every permutation of 1 to 6 numbers, and random lists of 100 and 500, were
  simulated and verified for every strategy.
- Error cases: `1 1`, `abc`, `2147483648`, `""`, unknown option, option after
  the numbers, and `--simple 3 2 3`.
- `valgrind --leak-check=full` on valid and invalid input.
- `norminette` on all files.

## Contributions

- **dinbarbo**: Makefile and `main.c`, the 11 instruction wrappers and the stack
  functions, `ft_atol`, the medium and complex strategies, the disorder metric,
  the adaptive strategy, `--bench`, and the strategy options.
- **vicarauj**: the raw operations (swap, push, rotate, reverse rotate), `ft_split`
  and the first version of the argument parsing, the project header, the simple
  strategy, and the testing and fixes of the parsing and `push`.

Both authors reviewed and can explain every part of the code.

## Resources

- [Big-O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)),
  which is the pair count behind the disorder metric
- The push_swap subject, and the `checker_linux` provided by the school
- Francinette and `norminette`

### Use of AI

AI assistance was used to review the implementation against the subject, identify
correctness, complexity-documentation, benchmark-label, and test-harness issues,
and help design focused validation cases. AI also helped draft this README and the
Makefile. The project authors remain responsible for understanding and defending
all code and documentation.