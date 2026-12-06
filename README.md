*This activity has been created as part of the 42 curriculum by yboutakh, basianno.*

# push_swap

## Description

**push_swap** sorts a list of integers using two stacks, `a` and `b`, and a fixed set of 11 operations. The program prints the shortest list of operations it can find to sort the numbers.

At the start, every number is in stack `a`, with the first argument on top, and `b` is empty. When the program ends, `a` must hold every number in ascending order, smallest on top, and `b` must be empty.

| Operation | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | take the top of `b` and put it on `a` / the reverse |
| `ra` / `rb` / `rr` | rotate up: the first element becomes the last (`a` / `b` / both) |
| `rra` / `rrb` / `rrr` | rotate down: the last element becomes the first (`a` / `b` / both) |

The aim of the project is to work with **algorithmic complexity** in practice. The program contains four strategies, each in a different complexity class, and an **adaptive** mode that picks one of them according to how **disordered** the input is.

Complexity is counted in the **number of push_swap operations generated**, not in CPU time.

### Disorder metric

Disorder is the share of pairs that are in the wrong order:

```
disorder = (number of pairs i < j with a[i] > a[j]) / (n(n-1)/2)
```

It is `0` for a sorted stack and `1` for a stack in reverse order. A random permutation gives about `0.5`. Disorder is measured **once, before any operation**.

## Instructions

### Compilation

```sh
make        # builds ./push_swap (and libft / ft_printf)
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

The project compiles with `cc -Wall -Wextra -Werror`.

### Usage

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <numbers...>
```

- The numbers can be separate arguments (`./push_swap 3 2 1`), a single quoted string (`./push_swap "3 2 1"`), or both.
- Without a strategy flag, the program uses `--adaptive`.
- Flags must come before the numbers. At most one strategy flag can be given. An unknown flag prints `Error`.
- The operations are printed on **stdout**, one per line.
- If the input is already sorted, nothing is printed.
- With no arguments, nothing is printed.

### Errors

The program prints `Error` followed by a newline on **stderr**, and frees all memory before exiting, when:
- an argument is not an integer;
- a number is outside the `int` range;
- a number appears twice;
- a flag is unknown, or two strategy flags are given.

### Benchmark mode

With `--bench`, the program also writes these metrics on **stderr** after sorting:

```
$> ./push_swap --bench 4 67 3 87 23
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 14
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 0 rb: 3 rr: 0 rra: 0 rrb: 1 rrr: 0
```

The strategy line shows the requested strategy, then the complexity class of the method that actually ran. With `--adaptive`, the name is `Adaptive` and the class is the one of the method picked for this disorder. With a forced strategy (for example, `--complex`), the line shows that strategy and its own class: `Complex / O(n log n)`.

Because the operations stay on stdout, they can still be piped to the checker:

```sh
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG              # OK
./push_swap $ARG | wc -l                             # number of operations
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
```

## Algorithms

### Common pre-processing: rank normalisation

Before sorting, each value is replaced by its **rank**, meaning the number of values smaller than it. The stack then holds the integers `0 … n-1` in the same order as the input. For example, `[-64324, 543, 5, -34343, 34, 1]` becomes `[0, 5, 3, 1, 4, 2]`.

Ranks keep the relative order, so the disorder and the sort are unchanged. They make every strategy simpler:
- **medium** chunks become plain ranges of ranks;
- **complex** can read the bits of small non-negative integers;
- negative numbers and big gaps between values do not matter any more.

Both stacks are `int` arrays of size `n`, allocated once. `data[0]` is the top of the stack.

### 1. Simple: selection sort adaptation, O(n²)

**How it works**
1. While `a` holds more than 3 elements:
   - find the position `p` of the minimum;
   - bring it to the top by the shorter path: `p` × `ra`, or `size − p` × `rra`;
   - push it to `b` with `pb`.
2. Sort the last 3 elements with `sort_three`, which uses at most 2 operations: move the max to the bottom with `ra` or `rra`, then `sa` if needed. If only 2 elements remain, use `sa` if needed.
3. Push everything back to `a` with `pa`. The elements come back in ascending order, because `b` holds them with the largest on top.

**Complexity**
- Bringing the minimum up costs at most `size/2` rotations. The sum over every step is about `n²/4`, plus `2n` pushes. That gives **O(n²)** operations.
- Space is O(1) on top of the two stacks.

### 2. Medium: chunk-based sorting with √n-sized chunks, O(n√n)

**Phase 1: push `a` to `b` chunk by chunk**
- The ranks are split into ranges of size `chunk = 2·⌈√n⌉`. Let `limit` be the upper bound of the current range.
- `bring_closest` looks for the nearest element whose rank is below `limit`, both from the **top** of `a` (index `top`) and from the **bottom** (index `bottom`). It brings it up by the cheaper path: `top` × `ra`, or `size − bottom` × `rra`.
- That element is pushed with `pb`. If it belongs to the **lower half** of the current chunk (rank `< limit − chunk/2`), it is also sent to the bottom of `b` with `rb`. As a result, the large values of each chunk stay near the top of `b`, and the small values gather near the bottom.
- When `b.size` reaches `limit`, the chunk is complete, and `limit` grows by `chunk`.

**Phase 2: bring everything back in order**
- Repeat until `b` is empty: find the max of `b`, bring it to the top with `rb` or `rrb` (shorter path), then `pa`.
- `a` is rebuilt from its largest value down to its smallest.

**Complexity**
- There are about `n / chunk = O(√n)` chunks. In phase 1, finding the elements of one chunk costs at most `O(n)` rotations, so the whole phase costs `O(n·√n)`.
- In phase 2, `b` is grouped by chunk, so the current max is never more than `O(chunk) = O(√n)` positions from the top or the bottom. That costs `O(√n)` per element, so `O(n√n)` in total.
- Total: **O(n√n)** operations. Space is O(1) extra.

**Why `2·√n` and not `√n`**

The chunk size only changes the constant, not the complexity class. It was tuned by measurement:

| chunk size | 100 numbers | 500 numbers |
|---|---|---|
| √n | 771 | 7398 |
| 1.5·√n | 700 | 6288 |
| **2·√n** | **659** | **5895** |
| 2.5·√n | 654 | 5855 |
| 3·√n | 664 | 5967 |

`2·√n` sits on the plateau. It is close to the best value for both sizes and simple to compute with integers. No `math.h` is used: `ft_sqrt` is a small loop that finds the smallest `k` with `k² ≥ n`.

### 3. Complex: LSD binary radix sort adaptation, O(n log n)

**How it works**
- The ranks fit in `B = ⌈log₂ n⌉` bits. For example, 9 bits are enough for 500 numbers, since 499 < 2⁹. Bit `k` of `x` is read with `(x >> k) & 1`.
- The sort makes `B` passes, starting from the least significant bit. Each pass `k` works in two steps:
  1. **`b` side.** Each element already in `b` has bit `k−1` equal to `0`. If its bit `k` is `1`, it goes back to `a` with `pa`. Otherwise, it stays in `b` with `rb`.
  2. **`a` side.** For every element of `a`, exactly once: if its bit `k` is `0`, `pb`; otherwise `ra`.
- After the last pass, everything left in `b` is pushed back with `pa`.

The number of iterations is saved **before** each loop. This matters because `pa` and `pb` change the sizes while the loop runs.

Each pass is **stable**: elements with the same bit keep their relative order. After the pass on the highest bit, the stack is therefore sorted by every bit, which means it is fully sorted.

**Optimisation over a plain radix sort**

A plain radix sort empties `b` after every pass. But an element whose next bit is `0` is pushed back to `b` by the very next pass. Here, `b` is filtered on the next bit instead, so those useless `pa` + `pb` pairs disappear:

| | 100 numbers | 500 numbers |
|---|---|---|
| plain radix | 1084 | 6784 |
| **filtered radix** | **913** | **5765** |

**Complexity**
- There are `⌈log₂ n⌉` passes, and each pass touches every element at most twice (once in `b`, once in `a`). That gives at most `2n·⌈log₂ n⌉ + n` operations, so **O(n log n)**.
- The operation count does not depend on the input order (a sorted input is detected first and prints nothing). Space is O(1) extra.

### 4. Adaptive: selection by disorder

The thresholds are the ones required by the subject:

| disorder `d` | method used | complexity |
|---|---|---|
| `d < 0.2` | simple | O(n²) |
| `0.2 ≤ d < 0.5` | medium | O(n√n) |
| `d ≥ 0.5` | complex | O(n log n) |

**Rationale**
- The more disordered the input, the more operations a sort needs, so stronger asymptotic methods are kept for the most disordered inputs.
- A random input has `d ≈ 0.5`, so random benchmarks land on **medium** or **complex**, our two fastest strategies at 100–500 numbers.
- A sorted input (`d = 0`) prints no operation at all.
- The chosen method is saved in `data->used`, so `--bench` can show the complexity class that was really used (for example, `Adaptive / O(n√n)`).

**Complexity**
- Computing the disorder takes `O(n²)` comparisons, but **zero operations**. After that, the operation count is the one of the chosen method, which matches the class required for each regime.
- Space is O(n): the two stacks, plus one temporary array during rank normalisation.

### Measured results

Average over 50 random permutations per size:

| strategy | 100 numbers | 500 numbers |
|---|---|---|
| simple | 1450 | 32 199 |
| medium | **659** | 5895 |
| complex | 913 | **5765** |
| adaptive (default) | 795 | 5833 |

Required thresholds: fewer than 2000 operations for 100 numbers and fewer than 12 000 for 500. Both are met. The results also reach "good" (< 1500 / < 8000), and medium reaches "excellent" (< 700) on 100 numbers.

**O(n√n) vs O(n log n) in practice**

Big-O ignores constants. Our medium makes about `0.5·n√n` operations, and our radix about `1.3·n·log₂n`. That is why medium wins on small inputs, while complex wins clearly as `n` grows:

| n | medium | complex |
|---|---|---|
| 100 | 699 | 913 |
| 500 | 5811 | 5765 |
| 2 000 | 42 894 | 28 060 |
| 5 000 | 159 652 | 83 324 |
| 20 000 | 1 230 928 | 383 296 |

### Known trade-offs

- **The strategies are kept "pure".** Adaptive follows the subject's thresholds strictly. A tiny but fully disordered input (for example, 3 numbers in reverse order, `d = 1`) therefore goes to the radix sort, which uses a few more operations than a hand-written small sort would.
- **Simple is a plain selection sort.** On large inputs with low disorder (500 numbers, `d` between 0.1 and 0.2), it stays correct and O(n²) as required, but uses many operations. Medium would do better on the same inputs. This never happens on random inputs.

## Contributions

| Part | Author |
|---|---|
| Stack operations (`sa` … `rrr`) and operation counting | basianno |
| Argument parsing: flags, number validation, `int` overflow, duplicates, quoted lists | basianno |
| Error handling and memory cleanup (`error_exit`, `free_all`) | basianno |
| `main` and program flow | basianno |
| Disorder metric | yboutakh |
| Rank normalisation (`rank_input`) and stack utilities (`find_min`, `find_max`) | yboutakh |
| Simple, medium, complex and adaptive strategies, strategy dispatch (`sort_stack`) | yboutakh |
| Benchmark output (`--bench`) | yboutakh |
| README | yboutakh / basianno |

## Resources

- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Selection sort (Wikipedia)](https://en.wikipedia.org/wiki/Selection_sort)
- [Bucket sort (Wikipedia)](https://en.wikipedia.org/wiki/Bucket_sort): the idea behind chunk-based sorting
- [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort)
- [Inversion (discrete mathematics) (Wikipedia)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the basis of the disorder metric
- [Bitwise operations in C (Wikipedia)](https://en.wikipedia.org/wiki/Bitwise_operations_in_C)
- `man 3 malloc`, `man 2 write`, the Valgrind manual

### AI usage

AI was used by yboutakh as a tutor and reviewer: explaining concepts (pointers, Big-O, bitwise operations, the sorting algorithms), reviewing the code written by yboutakh with hints rather than fixes, and drafting this README.

AI was used by basianno as a teacher for his parts (stack operations, parsing, error handling): it explained the concepts he did not know yet, tested his code, and helped him with his bugs.
