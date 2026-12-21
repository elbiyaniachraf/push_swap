*This project has been created as part of the 42 curriculum by aisabri, ael-biya.*

# push_swap

## Description

`push_swap` is a sorting algorithm project from the 42 curriculum.

The objective is to sort a list of integers in ascending order using two stacks (`a` and `b`) and a limited set of operations.

The program generates a sequence of instructions to sort stack `a`, while aiming to minimize the total number of operations.

The project implements three sorting algorithms and an adaptive strategy:

| Strategy | Flag | Operation Complexity |
|---|---|---|
| Simple (Selection Sort) | `--simple` | O(n²) |
| Medium (Chunk Sort) | `--medium` | O(n√n) |
| Complex (Radix Sort) | `--complex` | O(n log n) |
| Adaptive | `--adaptive` | Depends on input disorder |

The Adaptive strategy is selected by default. It analyzes the initial disorder of the stack and chooses an appropriate sorting algorithm.

An optional `--bench` flag displays information about the sorting process, including the selected strategy and the number of operations performed.

The project also includes a bonus `checker` program that verifies whether a sequence of instructions correctly sorts the stack.

## Features

- Two array-based stacks.
- Eleven stack operations.
- Input validation and duplicate detection.
- Integer rank normalization.
- Three sorting algorithms.
- Adaptive algorithm selection based on disorder.
- Operation counting.
- Benchmark mode.
- Bonus checker.
- No global variables.

## Instructions

### Compilation

Clone the repository and enter the project directory:

```bash
git clone <repository-url>
cd push_swap
```

Compile the mandatory program:

```bash
make
```

Compile the bonus checker:

```bash
make bonus
```

The following Makefile commands are available:

| Command | Description |
|---|---|
| `make` | Compile `push_swap` |
| `make bonus` | Compile `checker` |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and executables |
| `make re` | Clean and recompile the mandatory program |

Compilation flags:

```bash
cc -Wall -Wextra -Werror
```

### Usage

General syntax:

```bash
./push_swap [strategy] [--bench] <integers...>
```

Available strategies:

```bash
--simple
--medium
--complex
--adaptive
```

If no strategy is specified, the Adaptive strategy is used.

Examples:

```bash
# Default strategy
./push_swap 3 2 1

# Simple strategy
./push_swap --simple 5 4 3 2 1

# Medium strategy
./push_swap --medium 8 3 5 1 9 2

# Complex strategy
./push_swap --complex 7 2 6 1 5 3

# Adaptive strategy
./push_swap --adaptive 4 2 8 1 6

# Benchmark mode
./push_swap --bench 5 3 4 1 2
```

Integers can be provided as separate arguments or as a space-separated string:

```bash
./push_swap 3 2 1
./push_swap "3 2 1"
```

The first integer represents the top of stack `a`.

### Input validation

The program checks the input before sorting.

- Only valid integers are accepted.
- Values must fit within the `int` range.
- Duplicate values are not allowed.
- Invalid arguments or flags produce `Error` on standard error.
- Repeated strategy or benchmark flags are rejected.
- With no arguments, the program produces no output.

Flags must be provided before the integers.

### Benchmark mode

The `--bench` flag displays additional information about the sorting process.

Example:

```bash
./push_swap --bench 5 3 4 1 2
```

Benchmark information is printed to standard error, keeping the sorting instructions on standard output.

The benchmark displays:

- Initial disorder percentage.
- Selected sorting strategy.
- Total number of operations.
- Number of executions of each operation.

This allows the performance of different strategies to be compared.

## Algorithms

Before sorting, the program normalizes the input values into ranks.

Each integer is replaced by its position in the sorted order, producing consecutive values from `0` to `n - 1`.

For example:

```text
Original:   40  -5  20  10
Normalized:  3   0   2   1
```

This makes the sorting algorithms independent of the original integer values.

### 1. Simple Strategy – Selection Sort

**Operation complexity: O(n²)**

The Simple strategy uses an approach based on Selection Sort.

How it works:

1. Find the smallest element in stack `a`.
2. Bring it to the top using `ra` or `rra`, choosing the shorter direction.
3. If the remaining stack is already sorted, stop pushing elements.
4. Otherwise, push the smallest element to stack `b` using `pb`.
5. Repeat until stack `a` is sorted or empty.
6. Push all elements from `b` back to `a` using `pa`.

This strategy is particularly useful for small or nearly sorted inputs because it can stop early when the remaining stack is already sorted.

### 2. Medium Strategy – Chunk Sort

**Operation complexity: O(n√n)**

The Medium strategy divides the normalized ranks into consecutive groups called chunks.

The number of chunks is calculated using approximately half the square root of the input size, with a minimum of one chunk.

How it works:

1. Calculate the number of chunks and the size of each chunk.
2. Start with the highest rank range.
3. Scan stack `a`:
   - If the top element belongs to the current chunk, push it to stack `b` using `pb`.
   - Otherwise, rotate stack `a` using `ra`.
4. After processing the current chunk, find the largest element in stack `b`.
5. Bring it to the top using `rb` or `rrb`, choosing the shorter direction.
6. Push it back to stack `a` using `pa`.
7. Repeat the process with the next lower chunk.

By processing chunks from the highest ranks to the lowest and restoring their elements in descending order, stack `a` is progressively built in ascending order.

This approach reduces unnecessary movements compared with the Simple strategy and performs well on moderately disordered inputs.

### 3. Complex Strategy – Radix Sort

**Operation complexity: O(n log n)**

The Complex strategy uses the Least Significant Digit (LSD) Radix Sort algorithm.

Since the input values have been normalized into ranks, they can be sorted using their binary representation.

How it works:

1. Start with the least significant bit.
2. Examine the current bit of the top element in stack `a`.
3. If the bit is `0`, push the element to stack `b` using `pb`.
4. If the bit is `1`, rotate stack `a` using `ra`.
5. After processing all elements, push everything back from `b` to `a` using `pa`.
6. Move to the next bit and repeat.
7. Continue until all significant bits have been processed.

Each pass distributes elements according to one bit while preserving their relative order. After processing all significant bits, the stack is sorted.

Radix Sort is particularly useful for large inputs because its operation count depends on the number of elements and the number of bits, rather than the initial order.

### 4. Adaptive Strategy

The Adaptive strategy automatically selects the sorting algorithm according to the initial disorder of the stack.

**Disorder calculation**

Disorder measures how far the stack is from being sorted.

It is calculated using mistakes:

```text
disorder = mistakes / total_pairs
```

An mistake is a pair of elements where an earlier element is greater than a later element.

The result ranges from `0` to `1`:

- `0`: The stack is already sorted.
- `1`: The stack is completely reversed.

**Strategy selection**

| Disorder | Selected Algorithm | Operation Complexity |
|---|---|---|
| d < 0.2 | Simple | O(n²) |
| 0.2 ≤ d < 0.5 | Medium | O(n√n) |
| d ≥ 0.5 | Complex | O(n log n) |

For inputs containing five or fewer elements, the Adaptive strategy uses dedicated small sorting algorithms instead.

**Why this approach?**

- Simple is suitable for nearly sorted inputs because it can stop early.
- Medium handles moderately disordered inputs using chunks.
- Complex is suitable for highly disordered inputs because Radix Sort provides predictable operation counts.

The objective is to select an algorithm that reduces unnecessary operations according to the initial arrangement of the input.

**Complexity note:** The complexities above describe the number of push_swap instructions. Disorder calculation and rank normalization each require O(n²) CPU time. The stack storage and temporary normalization array require O(n) memory.

## Testing

The following commands can be used to test the program with random inputs.

Generate 100 random numbers:

```bash
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
```

Count the number of operations:

```bash
./push_swap $ARG | wc -l
```

Verify the result using the bonus checker:

```bash
./push_swap $ARG | ./checker $ARG
```

Check memory leaks:

```bash
valgrind --leak-check=full ./push_swap $ARG
```

A successful sorting test should return:

```text
OK
```

## Bonus: Checker

The bonus part implements a `checker` program.

Its purpose is to verify whether a sequence of operations correctly sorts the given stack.

### How it works

1. The checker receives the initial integers as arguments.
2. It reads instructions from standard input, one instruction per line.
3. It executes the instructions on stacks `a` and `b`.
4. Once the input ends, it checks the final state of both stacks.

Possible results:

| Output | Meaning |
|---|---|
| `OK` | Stack `a` is sorted and stack `b` is empty. |
| `KO` | The final stacks are not in the expected state. |
| `Error` | Invalid arguments or invalid instructions. |

Example:

```bash
./push_swap 3 2 1 | ./checker 3 2 1
```

Expected output:

```text
OK
```

The checker also supports manually entering instructions:

```bash
./checker 3 2 1
pb
sa
pa
```

Press `Ctrl+D` to finish entering instructions.

## Contributions

This project was developed collaboratively by aisabri & ael-biya.

| Learner | Contributions |
|---|---|
| **aisabri** | Small and medium sorting algorithms, input validation, flag handling, benchmark mode, operation counters, bonus checker, Makefile. |
| **ael-biya** | Simple and complex sorting algorithms, stack implementation, stack operations, rank normalization, disorder calculation, testing and README. |

Both of us participated in reviewing and understanding the project.

## Resources

The following resources were used to understand the concepts and algorithms implemented in this project.

- [42 push_swap subject](https://cdn.intra.42.fr/pdf/pdf/226739/en.subject.pdf) – Project requirements.
- [Big O Notation](https://en.wikipedia.org/wiki/Big_O_notation) – Understanding algorithm complexity.
- [Selection Sort](https://en.wikipedia.org/wiki/Selection_sort) – Understanding the Simple strategy.
- [Radix Sort](https://en.wikipedia.org/wiki/Radix_sort) – Understanding the Complex strategy.
- [Stack Data Structure](https://en.wikipedia.org/wiki/Stack_(abstract_data_type)) – Understanding stack operations.
- [Binary Numbers](https://en.wikipedia.org/wiki/Binary_number) – Understanding binary representation and bit manipulation.

### Use of AI

AI tools were used as learning and development assistance during the project.

They were used for:

- Suggesting test cases and edge cases.
- Helping analyze operation counts and benchmark results.
- Reviewing explanations and improving the project documentation.

The implementation, testing and final technical decisions were carried out by us.