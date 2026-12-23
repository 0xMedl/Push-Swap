*This project has been created as part of the 42 curriculum by molaoui, elsalama.*

# push_swap

## Description

**push_swap** is a sorting project in C whose goal is to sort a stack of unique 32-bit signed integers (**stack A**) in ascending order using an auxiliary stack (**stack B**) and a restricted set of stack operations, while minimizing the total number of operations printed to `stdout`.

Key features of this implementation:
- **Four selectable strategies**: `--simple`, `--medium`, `--complex`, and `--adaptive` (default).
- **Disorder-based adaptive selection**: computes the normalized inversion ratio (`compute_disorder` in `rank.c`) before sorting to pick the appropriate algorithm.
- **Benchmark mode (`--bench`)**: prints disorder percentage, strategy name, Big-O complexity, total operation count, and per-operation counts to `stderr`.
- **Bonus checker (`checker_bonus.c`)**: reads operations from `stdin`, applies them to the input stack, and prints `OK` if stack A is sorted and stack B is empty, or `KO` otherwise.

---

## Instructions

### Compilation

Compile `push_swap`:

```bash
cc -Wall -Wextra -Werror main.c parse.c list.c stack_ops.c stack_push.c \
	stack_find.c ops_swap_push.c ops_rot.c ops_rrot.c out.c rank.c \
	strategy.c simple.c sort_small.c chunk.c radix.c bench.c -o push_swap
```

Compile the bonus `checker`:

```bash
cc -Wall -Wextra -Werror checker_bonus.c parse.c list.c stack_ops.c \
	stack_push.c stack_find.c out.c rank.c -o checker
```

### Execution

```bash
# Default (adaptive strategy)
./push_swap 4 67 3 87 23

# Input as a single quoted string
./push_swap "4 67 3 87 23"

# Force a specific sorting strategy
./push_swap --simple 5 2 8 1 4
./push_swap --medium 5 2 8 1 4
./push_swap --complex 5 2 8 1 4
./push_swap --adaptive 5 2 8 1 4

# Enable benchmark output (printed to stderr)
./push_swap --bench 4 67 3 87 23

# Verify with the bonus checker
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker $ARG
```

Invalid inputs (non-numeric tokens, overflow outside `[INT_MIN, INT_MAX]`, duplicates, or unknown flags) cause the program to print `Error` to `stderr` and exit with a non-zero status.

---

## Available Operations

| Operation | Description |
| :--- | :--- |
| `sa` | Swap the top 2 elements of stack `a` |
| `sb` | Swap the top 2 elements of stack `b` |
| `ss` | Perform `sa` and `sb` simultaneously |
| `pa` | Push the top element of `b` onto `a` |
| `pb` | Push the top element of `a` onto `b` |
| `ra` | Rotate stack `a` upward (top becomes bottom) |
| `rb` | Rotate stack `b` upward |
| `rr` | Perform `ra` and `rb` simultaneously |
| `rra` | Reverse rotate stack `a` downward (bottom becomes top) |
| `rrb` | Reverse rotate stack `b` downward |
| `rrr` | Perform `rra` and `rrb` simultaneously |

---

## Algorithms and Complexity Proofs

Before sorting, `assign_ranks` (`rank.c`) maps every integer to its unique rank in `[0, n - 1]`.  
Stacks are stored as **circular doubly linked lists** (`t_node` / `t_stack` in `push_swap.h`), so every primitive stack operation (`swap_top`, `push_top`, `rotate`, `rrotate`) runs in **O(1)** time.

### 1. Disorder Metric (`rank.c`)

`compute_disorder` counts all inverted pairs `(i, j)` with `i < j` and `rank[i] > rank[j]`, then divides by the total number of pairs `n(n - 1) / 2`:

```text
disorder = mistakes / (n * (n - 1) / 2)   ∈ [0.0, 1.0]
```

- `0.0` means the stack is already sorted.
- `1.0` means the stack is strictly reverse-sorted.
- Computing disorder checks every pair `(i, j)` with `i < j`, taking `n(n - 1) / 2 = O(n²)` comparisons in CPU time and **0 stack operations**.

### 2. Adaptive Strategy Selection (`strategy.c`)

When `--adaptive` (default) is selected:

| Condition | Chosen Strategy | Reported Complexity |
| :--- | :--- | :--- |
| `count <= 5` or `disorder < 0.2` | Simple (`simple_sort`) | `O(n²)` |
| `0.2 <= disorder < 0.5` | Medium (`chunk_sort`) | `O(n√n)` |
| `disorder >= 0.5` | Complex (`radix_sort`) | `O(n log n)` |

Justification:
- **Small or nearly sorted inputs (`count <= 5` or `disorder < 0.2`)**: constant/small overhead makes `simple_sort` efficient and keeps `sort_three` within at most 2 operations.
- **Moderately disordered inputs (`0.2 <= disorder < 0.5`)**: chunk sorting leverages the circular doubly linked list and shortest-path rotation (`bring_to_top_b`) for strong practical operation counts.
- **Heavily disordered inputs (`disorder >= 0.5`)**: binary radix sort gives a deterministic `O(n log n)` upper bound unaffected by worst-case input permutations.

---

### 3. Simple Sort Proof — `O(n²)` (`simple.c`, `sort_small.c`)

- We find the smallest rank `n - 3` times. Each time, bringing it to the top takes at most `n / 2` rotations (`ra` or `rra`), plus `1` `pb`.
- Sorting the last 3 elements (`sort_three`) takes at most `2` operations.
- Pushing everything back takes `n - 3` `pa` operations.
- **Result:** roughly `(n × n/2) + n` operations → **`O(n²)`**.

---

### 4. Medium / Chunk Sort Proof — `O(n√n)` (`chunk.c`)

- The stack is divided using a window size of `w ≈ 1.5√n` (`window_size`).
- **Push phase:** elements inside the window are pushed to `b` (`pb`), rotating smaller ones down (`rb`), splitting `n` elements into about `√n` chunks.
- **Pull phase:** each of the `n` maximum ranks is brought to the top of `b` along the shorter path (`bring_to_top_b`), which stays near `O(√n)` steps on average, and pushed back to `a` (`pa`).
- **Result:** `n` elements × `O(√n)` work → **`O(n√n)`**.

---

### 5. Complex / Binary Radix Sort Proof — `O(n log n)` (`radix.c`)

- Each rank is in `[0, n - 1]`, so it needs `⌈log₂ n⌉` binary bits (`how_many_bits`).
- For each bit pass, we check all `n` elements once (`ra` if bit is `1`, `pb` if bit is `0`) and push all `0`-bit elements back (`pa`).
- That is at most `2n` operations per bit pass (`~1.5n` on average).
- **Result:** `⌈log₂ n⌉` passes × `≤ 2n` operations → **`O(n log n)`**.

### 6. Space Complexity

- Each stack node (`t_node`) holds two integers and two pointers (`O(1)` space).
- Total memory allocated for `n` input integers is strictly **`O(n)`** across both stacks.

---

## Benchmark Mode (`--bench`)

When `--bench` is passed, summary statistics are written to `stderr` so `stdout` remains pure for piping into `checker`:

```text
[bench] disorder:  <percentage>
[bench] strategy:  <name> / <big_o>
[bench] total_ops:  <total>
[bench] sa:  <n>  sb:  <n>  ss:  <n>  pa:  <n>  pb:  <n>
[bench] ra:  <n>  rb:  <n>  rr:  <n>  rra:  <n>  rrb:  <n>  rrr:  <n>
```

---

## Project Structure

| File | Responsibility |
| :--- | :--- |
| `push_swap.h` | Data structures, strategy constants, and function prototypes |
| `main.c` | Program entry point, context initialization, and execution flow |
| `parse.c` | CLI flag parsing, integer validation, and overflow checks |
| `list.c` | Node creation, duplicate detection, and memory cleanup |
| `stack_ops.c` | Low-level `rotate`, `rrotate`, and `swap_top` primitives |
| `stack_push.c` | Low-level `push_top` primitive between stacks |
| `stack_find.c` | Rank lookup and shortest-rotation helpers |
| `ops_swap_push.c` | Tracked `sa`, `sb`, `ss`, `pa`, `pb` operations |
| `ops_rot.c` | Tracked `ra`, `rb`, `rr` operations |
| `ops_rrot.c` | Tracked `rra`, `rrb`, `rrr` operations |
| `rank.c` | Rank assignment, disorder calculation, and sorted check |
| `strategy.c` | Adaptive strategy selector, complexity labels, and dispatcher |
| `simple.c` | Simple sorting strategy (`O(n²)`) |
| `sort_small.c` | Specialized sorting routines for 2–3 elements |
| `chunk.c` | Chunk-based sorting strategy (`O(n√n)`) |
| `radix.c` | Binary radix sort strategy (`O(n log n)`) |
| `bench.c` | Benchmark statistics formatting and output to `stderr` |
| `out.c` | Output helpers and error handling |
| `checker_bonus.c` | Bonus checker reading operations from `stdin` |

---

## Resources

### Classic References
- 42 Network `push_swap` subject specification (`en.subject.pdf`).
- *Introduction to Algorithms* (CLRS) — asymptotic analysis, Radix Sort, and inversion counting.
- Circular doubly linked list data structures in C.

### AI Usage
AI assistance was used only for:
- Learning about complexity analysis .
- Searching about multiple algorithms.

All source code implementation, debugging, and algorithm design were written and verified by the learner (`molaoui elsalama`).
