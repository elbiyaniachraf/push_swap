*This project has been created as part of the 42 curriculum by aisabri, ael-biya.*

# push_swap

## Description

`push_swap` sorts a stack of integers using a second stack and a very small set of instructions (`sa sb ss pa pb ra rb rr rra rrb rrr`), and prints the **shortest list of instructions it can find** on the standard output.

The goal of the project is to experience algorithmic complexity concretely: the same input can cost a handful of operations or tens of thousands depending on the algorithm. The program therefore embeds **four strategies** and can pick one at runtime:

| Strategy | Flag | Complexity (in number of push_swap operations) |
|---|---|---|
| Simple (selection sort adaptation) | `--simple` | O(n²) |
| Medium (chunk-based sort) | `--medium` | O(n√n) |
| Complex (radix sort on ranks) | `--complex` | O(n log n) |
| Adaptive (chooses one of the above from the measured disorder) | `--adaptive` (default) | O(n²) / O(n√n) / O(n log n) depending on the regime |

An optional `--bench` flag prints metrics (disorder, strategy, operation counts) on `stderr` without touching the operation stream on `stdout`.

The **bonus** is a `checker` program that reads a list of operations on its standard input, applies them to the stack given as arguments and answers `OK` or `KO` (see [Bonus: checker](#bonus-checker)).

### Overview of the implementation

- **Stacks** are arrays (`t_stack`: `data`, `size`, `capacity`; `data[0]` is the top). Both stacks share one `t_stats` structure that counts every operation actually executed. No global variable is used.
- **Parsing** validates every argument (integer syntax, `int` range, duplicates) and fills stack `a`. Any error prints `Error\n` on `stderr`.
- **Normalization**: before sorting, every value is replaced by its rank in the sorted order (`0 … n-1`). All strategies work on ranks, so negative or huge values never matter.
- **Disorder** is measured on the initial stack, before any move (see below).
- Operations that would do nothing (e.g. `sa` on a stack with fewer than 2 elements) are **neither printed nor counted**.

## Instructions

### Compilation

```
make          # builds ./push_swap  (cc -Wall -Wextra -Werror)
make bonus    # builds ./checker
make clean    # removes object files
make fclean   # removes object files and the binaries
make re       # fclean + all
```

The Makefile does not relink if nothing changed.

### Usage

```
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

- Each integer must be its own argument; the first argument is the top of stack `a`.
- With no argument, nothing is printed.
- Invalid input (non-integer, out of `int` range, duplicate, unknown or repeated strategy flag) prints `Error` on `stderr` and exits with status 1.
- Flags must come before the numbers. `--adaptive` is the default.

Examples:

```
$ ./push_swap 2 1 3 6 5 8
$ ./push_swap --simple 5 4 3 2 1
$ ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
OK
$ ./push_swap --adaptive 0 one 2 3
Error
```

### Benchmark mode

```
$ ./push_swap --bench $(cat args.txt) 2> bench.txt | ./checker_linux $(cat args.txt)
OK
$ cat bench.txt
[bench] disorder: 49.93%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 5997
[bench] sa: 0 sb: 0 ss: 0 pa: 500 pb: 500
[bench] ra: 2840 rb: 1098 rr: 0 rra: 0 rrb: 1059 rrr: 0
```

(The numbers above are only an illustration of the format.)

### Testing

```
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | wc -l                 # number of operations
./push_swap $ARG | ./checker_linux $ARG  # OK / KO
./push_swap $ARG | ./checker $ARG        # OK / KO with our own checker
valgrind --leak-check=full ./push_swap $ARG > /dev/null
```

## Algorithms

### Disorder metric

`disorder = mistakes / total_pairs`, where a *mistake* is a pair `(i, j)` with `i < j` and `a[i] > a[j]` (an inversion) and `total_pairs = n(n-1)/2`. It is `0` for a sorted stack and `1` for a reversed one. It is computed once, before any operation, in O(n²) time and O(1) extra space. It is not counted as a push_swap operation.

### Small inputs (adaptive mode, n ≤ 5)

For 2 and 3 elements a fixed handful of `sa/ra/rra` (at most 2 operations for 3 elements) is enough. For 4 and 5 elements the smallest elements are pushed to `b` (rotating `a` in the shortest direction), the remaining three are sorted, then everything is pushed back. These cases are only used by the default strategy: with an explicit flag, the requested strategy is always used, whatever the size.

### Simple strategy: selection sort (O(n²))

Repeat: find the minimum of `a`, rotate it to the top with `ra` or `rra` (whichever is shorter), `pb`. When `a` is sorted (or empty), push everything back with `pa`. Because the minima are pushed in increasing order, `b` ends up with the largest element on top, so each `pa` puts the next element in the right place.

- **Time**: n pushes, each preceded by at most n/2 rotations, so at most about n²/2 + 2n operations, i.e. O(n²).
- **Space**: O(1) extra (the min search uses no auxiliary array).
- **Why it is useful**: it stops as soon as the remainder of `a` is already sorted, so nearly sorted inputs finish after very few pushes.

### Medium strategy: chunk sort (O(n√n))

The ranks are split into k = ⌊√n / 2⌋ consecutive chunks (at least 1); the chunk size is ⌈n/k⌉. The factor 1/2 was tuned experimentally: it gave the fewest operations on random inputs of 100 and 500 numbers.

1. **Phase 1 (a → b)**: for each chunk, in increasing order, look for the element of the chunk that is closest to the top of `a` (reached with `ra`) or to its bottom (reached with `rra`), whichever is nearer, and `pb` it. Elements from the lower half of the chunk are also rotated to the bottom of `b` (`rb`), so that `b` is roughly ordered by chunk, with the largest values near the top.
2. **Phase 2 (b → a)**: repeatedly bring the largest element of `b` to the top (`rb` or `rrb`, shortest direction) and `pa`. `a` is then built from the largest to the smallest value, and ends sorted.

- **Time (upper bound)**: phase 1 does at most one pass over `a` per chunk, i.e. k·n = O(n√n) rotations, plus n pushes. In phase 2 the largest remaining element always lies within about one chunk size from the top or the bottom of `b`, i.e. O(√n) rotations, repeated n times: O(n√n).
- **Space**: O(1) extra.

### Complex strategy: LSD radix sort on ranks (O(n log n))

Because values were replaced by ranks `0 … n-1`, only `⌈log₂ n⌉` bits matter. For each bit from the least significant one: scan the current `a` once; if the bit is 0, `pb`, otherwise `ra`; then `pa` everything back. Each pass is stable, so after the last bit `a` is sorted.

- **Time**: each pass costs at most n (`pb`/`ra`) + n (`pa`) operations, with `⌈log₂ n⌉` passes: at most 2n·⌈log₂ n⌉ = O(n log n). The cost does not depend on the initial order.
- **Space**: O(1) extra.

### Adaptive strategy

The disorder is measured first, then:

| Disorder | Method | Required class |
|---|---|---|
| `< 0.2` | simple (selection with early exit) | O(n²) |
| `0.2 ≤ d < 0.5` | medium (chunks) | O(n√n) |
| `≥ 0.5` | complex (radix) | O(n log n) |

**Rationale for the thresholds.** The class assigned to each regime comes from the subject; the choice of internal technique is ours:

- Radix sort always pays about 2n·log n operations, even on an almost sorted stack, so it is wasteful when the input is close to sorted. Selection sort with early exit pays roughly in proportion to the number of elements that are out of place, so it wins at low disorder (for instance, 100 numbers with a few adjacent swaps take about 200 operations with the simple strategy versus about 1000 with radix).
- Chunk sort sits between the two: it is cheaper than radix on moderately disordered inputs and does not degrade as badly as selection sort.
- On a fully random input the disorder is about 0.5, which is why the high-disorder regime uses the strategy whose cost is independent of the order and whose worst case is bounded (radix: always about 2n·⌈log₂ n⌉).

**Complexity (upper bounds, push_swap model).** Each regime runs one of the three algorithms above, so the cost is O(n²) below 0.2, O(n√n) in [0.2, 0.5) and O(n log n) from 0.5. Space: the two stacks (2n integers), a temporary array of n integers during normalization, and O(1) extra for every strategy.

### Benchmarks (random inputs, our measurements)

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| adaptive (default) | ≈ 650 (chunks) or ≈ 1085 (radix), depending on the disorder drawn | ≈ 5800 (chunks) or ≈ 6800 (radix) |
| `--simple` | ≈ 1400 | ≈ 32000 |
| `--medium` | ≈ 620 – 720 | ≈ 5800 – 6050 |
| `--complex` | 1084 | 6784 |

Targets of the subject: 100 numbers `< 2000` (pass) / `< 1500` (good) / `< 700` (excellent); 500 numbers `< 12000` / `< 8000` / `< 5500`.

## Bonus: checker

`make bonus` builds `./checker`, which takes the same list of integers as `push_swap` (first argument = top of `a`) and reads the operations from the standard input, one per line.

- Once the input is exhausted (Ctrl+D), the operations are checked against the stack: `OK` on `stdout` if `a` is sorted and `b` is empty, `KO` otherwise.
- `Error` on `stderr` if an argument is not an integer, is out of `int` range, is duplicated, or if an instruction does not exist or is badly formatted (e.g. extra spaces around it).
- Without argument, it prints nothing.
- It reuses the stack and operation code of `push_swap` (`op_*.c`, parsing) and reads its input with a `get_next_line`-style reader (`gnl_bonus.c`, `gnl_utils_bonus.c`).

```
$ ./checker 0 9 1 8 2
pb
ra
pb
ra
sa
ra
pa
pa
OK
$ ./push_swap 3 2 1 0 | ./checker 3 2 1 0
OK
$ echo "foo" | ./checker 3 2 1
Error
```

## Project structure

```
Makefile  push_swap.h  main.c  run.c
parsing.c  parsing_utils.c  flags.c  ft_split.c   argument and flag parsing
stack_init.c  free.c  stack_utils.c               stack allocation and helpers
normalize.c  disorder.c                           ranks and disorder metric
counter.c  bench.c                                operation counters and --bench output
utils.c                                           ft_strlen, ft_putstr_fd, ft_putnbr_fd, ft_strcmp
op_swap.c  op_push.c  op_rotate.c  op_reverse.c   the 11 operations
sort_small.c  sort_simple.c  sort_medium.c        strategies
sort_complex.c  sort_adaptive.c  sort_utils.c
checker_bonus.c  checker_utils_bonus.c  checker_bonus.h   bonus: checker
gnl_bonus.c  gnl_utils_bonus.c  gnl_bonus.h              bonus: line reader
```

## Contributions

| Learner | Contribution |
|---|---|
| aisabri | - Argument parsing and error handling (`parsing.c`, `parsing_utils.c`, `flags.c`, `ft_split.c`, `main.c`, `run.c`)<br>- Benchmark mode and counters (`bench.c`, `counter.c`, `utils.c`)<br>- Bonus checker (`checker_bonus.c`, `checker_utils_bonus.c`, `gnl_bonus.c`, `gnl_utils_bonus.c`)<br>- Makefile and README |
| ael-biya | - Stack structure and the 11 operations (`stack_init.c`, `stack_utils.c`, `free.c`, `op_*.c`)<br>- Rank normalization and disorder metric (`normalize.c`, `disorder.c`)<br>- Sorting strategies: simple, medium, complex, adaptive and small cases (`sort_*.c`)<br>- Tests and benchmark measurements |

Both learners reviewed the whole code base and can explain every part of it.

## Resources

- Big-O notation: https://en.wikipedia.org/wiki/Big_O_notation
- Selection sort: https://en.wikipedia.org/wiki/Selection_sort
- Radix sort: https://en.wikipedia.org/wiki/Radix_sort
- Stack (abstract data type): https://en.wikipedia.org/wiki/Stack_(abstract_data_type)

### Use of AI

- explaining concepts (complexity in the push_swap model, why radix works on ranks, how chunking works) and helping to choose the architecture (array-based stacks, shared counters, no global variable);
- suggesting test cases and edge cases, and helping to measure operation counts;
- helping to draft this README.

