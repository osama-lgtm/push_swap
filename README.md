# push_swap

A C implementation of `push_swap` that sorts a stack of unique 32-bit signed integers using two stacks (`a` and `b`) and a constrained set of stack operations, printing the resulting instruction sequence to `stdout`.

## Build

Compiled with `cc` using `-Wall -Werror -Wextra`:

```bash
make        # Build the push_swap executable
make clean  # Remove object files (.o)
make fclean # Remove object files and the push_swap executable
make re     # Rebuild from scratch
```

## Usage

```bash
./push_swap [--bench] [--simple | --medium | --complex | --adaptive] <numbers...>
```

- **No arguments**: Exits immediately with status `0`.
- **Flags**:
  - `--bench`: Enables benchmark mode, tracking disorder and operation counts before printing summary metrics via `print_benchmark`.
  - `--simple`, `--medium`, `--complex`, `--adaptive`: Selects the sorting strategy. At most one strategy flag and one `--bench` flag may be provided (in either order) before the integer arguments.
- **Errors**: Invalid arguments, integer overflows, duplicate numbers, or invalid flag combinations write `Error` to `stderr` and exit with status `1`.

### Examples

```bash
./push_swap 4 2 5 1 3
./push_swap --medium 42 -7 0 19 8
./push_swap --bench --complex 10 3 7 1 9 2
```

## Input Validation & Disorder

- **Validation (`check.c`)**:
  - Accepts optional leading `+` or `-` signs followed by digits.
  - Enforces 32-bit signed integer bounds (`-2147483648` to `2147483647`), ignoring leading zeros.
  - Rejects duplicate values and malformed or repeated flags.
- **Disorder Metric (`disorder.c`)**:
  - `compute_disorder` measures how unsorted `stack_a` is by computing the ratio of inversions to total pairs: `inversions / (n * (n - 1) / 2)` (returns `0.0` when fewer than 2 elements are present).

## Stack Operations

| Operation | File | Description |
| :--- | :--- | :--- |
| `pa` / `pb` | `push.c` | Push the top element from `b` to `a` (`pa`) or from `a` to `b` (`pb`). |
| `ra` / `rb` / `rr` | `rotate.c` | Shift all elements up by 1 (first element becomes last) on `a`, `b`, or both. |
| `rra` / `rrb` / `rrr` | `reverse_rotate.c` | Shift all elements down by 1 (last element becomes first) on `a`, `b`, or both. |
| `sa` / `sb` / `ss` | `swap.c` | Swap the top two elements on `a`, `b`, or both (`sa` is used in small-stack sorting). |

## Sorting Algorithms

- **Small Stacks (`disorder.c`)**: Dedicated routines `when_3elems` and `when_5elems` handle 3-element and 5-element inputs directly.
- **Medium Algorithm (`medium_alg.c`)**: Rank-based chunk sort.
  - Assigns 0-based ranks to each value in `stack_a`.
  - Splits elements into chunks sized using `get_chunk_count` (smallest `i` where `i * i >= size`) and pushes each chunk to `stack_b`.
  - Repeatedly locates the maximum value in `stack_b`, rotates it to the top via the shortest path (`rb` or `rrb`), and pushes it back to `stack_a`.
- **Complex Algorithm (`complex_alg.c`)**: Bitwise LSB radix sort (`radix_sort`) operating on 0-based ranks.
  - Iterates over each bit position, pushing elements with a `0` bit to `stack_b` (`pb`) and rotating elements with a `1` bit (`ra`), then pushes all elements back to `stack_a` (`pa`).

## Project Files

Based on the `Makefile`, the project is organized across the following files:

| File | Role |
| :--- | :--- |
| `push_swap.c` | Program entry point, benchmark initialization, validation, and strategy dispatch |
| `check.c` | Flag parsing, integer validation, overflow checks, and duplicate detection |
| `disorder.c` | Disorder ratio calculation, stack size helper, and 3/5-element sorts |
| `list_modif.c` | Linked-list stack helpers (`ft_lstnew`, `ft_lstlast`, `ft_lstadd_back`, `free_stack`) |
| `push.c` | `pa` and `pb` operations |
| `rotate.c` | `ra`, `rb`, and `rr` operations |
| `reverse_rotate.c` | `rra`, `rrb`, and `rrr` operations |
| `medium_alg.c` | Rank-based chunk sorting algorithm |
| `complex_alg.c` | Bitwise radix sorting algorithm |
| `Makefile` | Build configuration for `push_swap` |
| `stacks.h`, `store_in_stack.c`, `strat_select.c`, `write.c`, `swap.c`, `simple_alg.c` | Referenced in `Makefile` (header, stack population, strategy selection, output/benchmark printing, swap ops, simple algorithm) |
