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

Use the provided `Makefile`:

```bash
# Build push_swap (mandatory)
make

# Build both push_swap and the bonus checker
make bonus

# Remove object files
make clean

# Remove object files and executables
make fclean

# Rebuild from scratch
make re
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
Stacks are stored as **circular doubly linked lists** (`t_node` / `t_stack` in `push_swap.h`), so every primitive stack operation (`swap_top`, `push_top`, `rotate`, `rrotate`) runs in **O(1)** time. All algorithm complexities below are analyzed in the **Push_swap operation model** (total stack operations emitted).

### 1. Disorder Metric (`rank.c`)

`compute_disorder` counts all inverted pairs `(i, j)` with `i < j` and `rank[i] > rank[j]`, then divides by the total number of pairs `n(n - 1) / 2`:

```text
disorder = mistakes / (n * (n - 1) / 2)   ∈ [0.0, 1.0]
```

- `0.0` means the stack is already sorted.
- `1.0` means the stack is strictly reverse-sorted.
- Computing disorder checks every pair `(i, j)` with `i < j`, taking `n(n - 1) / 2 = O(n²)` CPU comparisons and **0 stack operations**.

### 2. Adaptive Strategy Selection (`strategy.c`)

When `--adaptive` (default) is selected:

| Condition | Chosen Strategy | Reported Complexity |
| :--- | :--- | :--- |
| `count <= 5` or `disorder < 0.2` | Simple (`simple_sort`) | `O(n²)` |
| `0.2 <= disorder < 0.5` | Medium (`chunk_sort`) | `O(n√n)` |
| `disorder >= 0.5` | Complex (`radix_sort`) | `O(n log n)` |

**Rationale for thresholds and strategy selection:**
- **Tiny or low-disorder inputs (`count <= 5` or `disorder < 0.2`)**: handles 2–5 elements with minimal constant overhead (`sort_three` takes at most 2 operations) and satisfies the subject's `O(n²)` low-disorder regime.
- **Moderate-disorder inputs (`0.2 <= disorder < 0.5`)**: sliding-window chunk sorting leverages the circular doubly linked list and shortest-path rotations (`bring_to_top_b`) to achieve `O(n√n)` operations with low practical move counts.
- **High-disorder inputs (`disorder >= 0.5`)**: binary LSD radix sort provides a deterministic `O(n log n)` upper bound unaffected by worst-case input permutations.

---

### 3. Simple Sort Proof — `O(n²)` (`simple.c`, `sort_small.c`)

- Minimum extraction finds the smallest remaining rank `n - 3` times. Bringing it to the top of `a` via shortest-path rotation (`bring_to_top_a`) takes at most `⌊m / 2⌋` rotations (`ra` or `rra`) when `m` elements remain, plus `1` `pb`.
- Sorting the final 3 elements (`sort_three`) takes at most `2` operations.
- Pushing all extracted elements back from `b` to `a` takes `n - 3` `pa` operations.
- **Upper bound:** `Σ(m / 2) + 2(n - 3) + 2 ≈ n² / 4 + O(n)` → **`O(n²)`**.

---

### 4. Medium / Chunk Sort Proof — `O(n√n)` (`chunk.c`)

- `window_size` computes `w = ⌊√n⌋ + ⌊√n⌋ / 2 ≈ 1.5√n = Θ(√n)` using integer math (0 stack operations).
- **Push phase (`push_to_b`):** every element is pushed once (`n` `pb` ops) and rotated to the bottom of `b` at most once (`≤ n` `rb` ops). Whenever `p` elements have been pushed, at least `w + 1` qualifying ranks (`≤ p + w`) remain in `a`, so each full lap of at most `n` `ra` rotations removes at least `w` elements. Across at most `⌈n / w⌉` laps, `ra` operations are bounded by `O(n² / w) = O(n√n)`.
- **Pull phase (`pull_phase`):** because elements were layered into an hourglass distribution in `b` within window width `w`, each maximum rank is within `O(w) = O(√n)` rotations of the top or bottom of `b`. Extracting all `n` ranks via shortest-path rotation (`bring_to_top_b`) + `pa` takes `n × O(√n) = O(n√n)` operations.
- **Upper bound:** `O(n√n) + O(n√n)` → **`O(n√n)`**.

---

### 5. Complex / Binary LSD Radix Sort Proof — `O(n log n)` (`radix.c`)

- Each rank lies in `[0, n - 1]`, requiring `d = ⌈log₂ n⌉` binary bits (`how_many_bits`).
- For each bit position from least significant (`0`) to most significant (`d - 1`), `traversal` inspects all `n` elements in `a` once (`ra` if bit is `1`, `pb` if bit is `0`), then `push_everything_back` returns all `0`-bit elements from `b` to `a` (`pa`).
- Each bit pass emits at most `2n` operations (`~1.5n` on average).
- **Upper bound:** `⌈log₂ n⌉ × 2n` → **`O(n log n)`**.

---

### 6. Space Complexity

- Each stack node (`t_node`) stores two integers and two pointers (`O(1)` memory).
- All algorithms operate in place across stacks `a` and `b` using only constant auxiliary variables, giving strictly **`O(n)`** total space complexity.

---

## Benchmark Mode (`--bench`)

When `--bench` is passed, summary statistics are written to `stderr` so `stdout` remains clean for piping into `checker`:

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
| `Makefile` | Build targets (`all`, `bonus`, `clean`, `fclean`, `re`) for `push_swap` and `checker` |
| `push_swap.h` | Data structures, strategy constants, and function prototypes |
| `main.c` | Program entry point, context initialization, and execution flow |
| `parse.c` | CLI flag parsing, integer validation, and 32-bit overflow checks |
| `list.c` | Circular doubly linked list node creation, duplicate detection, and memory cleanup |
| `stack_ops.c` | Low-level `rotate`, `rrotate`, and `swap_top` primitives |
| `stack_push.c` | Low-level `push_top` primitive between stacks |
| `stack_find.c` | Rank position lookup (`position_of_rank`) |
| `moves_to.c` | Shortest-path rotation helpers (`bring_to_top_a`, `bring_to_top_b`) |
| `ops_swap_push.c` | Tracked `sa`, `sb`, `ss`, `pa`, `pb` operations |
| `ops_rot.c` | Tracked `ra`, `rb`, `rr` operations |
| `ops_rrot.c` | Tracked `rra`, `rrb`, `rrr` operations |
| `rank.c` | Rank assignment, disorder calculation, and sorted check |
| `strategy.c` | Adaptive strategy selector, complexity labels, and dispatcher |
| `simple.c` | Simple sorting strategy (`O(n²)`) |
| `sort_small.c` | Specialized sorting routines for 2–3 elements |
| `chunk.c` | Sliding-window chunk sorting strategy (`O(n√n)`) |
| `radix.c` | Binary LSD radix sort strategy (`O(n log n)`) |
| `bench.c` | Benchmark statistics formatting and output to `stderr` |
| `out.c` | Output helpers (`put_str`, `put_nbr`, `put_percent`) |
| `utils.c` | String helpers (`str_len`, `same_str`) and error handling (`fail`) |
| `checker_bonus.c` | Bonus checker reading and executing operations from `stdin` |

---

## Individual Contributions

- **`elsalama`**:
  - Implemented the **Medium (`chunk.c`)** sliding-window chunk sort and **Complex (`radix.c`)** binary LSD radix sort algorithms.
  - Derived and documented the temporal complexity proofs for both chunk sort (`O(n√n)`) and binary radix sort (`O(n log n)`).
  - Contributed to input parsing (`parse.c`) and the bonus **`checker`** program (`checker_bonus.c`).
- **`molaoui`**:
  - Designed the core project architecture, data structures (`push_swap.h`), circular doubly linked list management (`list.c`), and main execution pipeline (`main.c`).
  - Implemented the low-level stack primitives (`stack_ops.c`, `stack_push.c`), tracked operation wrappers (`ops_swap_push.c`, `ops_rot.c`, `ops_rrot.c`), and stack navigation helpers (`stack_find.c`, `moves_to.c`).
  - Implemented coordinate compression and disorder calculation (`rank.c`), the **Simple** and small-stack sorting strategies (`simple.c`, `sort_small.c`), and the **Adaptive** strategy dispatcher (`strategy.c`).
  - Implemented core argument/flag parsing (`parse.c`), benchmark formatting and output utilities (`bench.c`, `out.c`, `utils.c`), the `Makefile`, and collaborated on the bonus **`checker`**.

Both learners reviewed, tested, and verified the entire codebase together and understand all mandatory and bonus components.

---

## Resources

### Classic References
- 42 Network `push_swap` subject specification (`en.subject.pdf`).
- *Introduction to Algorithms* (CLRS) — asymptotic analysis, Radix Sort, and inversion counting.
- Circular doubly linked list data structures in C.

### AI Usage
AI tools were used strictly as a learning and review aid for the following tasks and parts of the project:
- **Algorithm research and complexity analysis:** exploring candidate Push_swap sorting strategies and studying formal Big-O upper-bound proofs for `chunk_sort` (`O(n√n)`) and `radix_sort` (`O(n log n)`).
- **Testing and review:** identifying parsing/checker edge cases and verifying documentation completeness against project requirements.

All source code implementation, debugging, and testing were written and verified by both learners (`molaoui` and `elsalama`).