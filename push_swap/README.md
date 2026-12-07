# push_swap

Sort a list of integers using two stacks and a limited set of moves, printing
as few moves as possible. Part of the 42 curriculum.

```sh
make            # builds ./push_swap
make bonus      # builds ./checker

./push_swap 3 1 2                     # prints: ra
./push_swap 5 9 0 7 2 | ./checker 5 9 0 7 2   # prints: OK
```

## The rules

There are two stacks, **A** and **B**. At the start A holds the numbers (the
first argument on top) and B is empty. The goal is A sorted ascending, smallest
on top, with B empty. The only moves are:

| Move | Effect |
|------|--------|
| `sa` / `sb` / `ss` | swap the top two elements of A / B / both |
| `pa` / `pb` | take the top of B and put it on A / the top of A onto B |
| `ra` / `rb` / `rr` | rotate A / B / both: the top element goes to the bottom |
| `rra` / `rrb` / `rrr` | reverse rotate A / B / both: the bottom element goes to the top |

`push_swap` prints the moves, one per line. `checker` reads moves on stdin,
plays them and prints `OK` or `KO`. Both print `Error` on stderr for invalid
input: something that is not an integer, a number outside the `int` range, or
a duplicate.

## The algorithm

The strategy depends on how many numbers there are.

### 2 or 3 numbers

Two numbers need at most one `sa`. Three numbers have only six possible
orders, and each has a known answer of at most two moves (`sort_three` in
`srcs/push_swap/sort_small.c` lists them).

### 4 or 5 numbers

Push the smallest number to B (rotating A the short way to reach it) until
three are left, sort those three, then `pa` everything back. The numbers come
back in the right order: each one is smaller than all of A. This takes at most
10 moves for 5 numbers.

### 6 numbers or more: two phases

The idea: first move everything to B so that **B ends up almost sorted, largest
on top**. Then bring the numbers back to A largest first, so A builds up sorted
from the bottom. Because B is almost sorted, the next number to bring back is
always near the top or the bottom of B, so it is cheap to reach.

Both phases speak in **ranks**: a number's rank is its index in the sorted
input (rank 0 is the smallest). The program sorts a copy of the input to get
them.

#### Phase 1: A → B, a window that grows outward from the median

1. Start with a **window of ranks** centered on the median:
   `median - step .. median + step`.
2. Among the numbers of A whose rank is in the window, find the one that is
   cheapest to bring to the top of A. Only two numbers can be: the first match
   from the top (reached with `ra`) and the first from the bottom (reached with
   `rra`). Bring it up and `pb` it.
3. If that number is at or below the median, `rb` it: it sinks to the bottom
   of B. A number above the median stays on top.
4. When A has no number left in the window, widen the window by `step` on
   each side, and continue until A is empty.

Why this sorts B: the window grows away from the median, so the numbers pushed
later are further from it. Large numbers stay on top, and each newer one is
larger: the top of B grows toward the largest. Small numbers sink to the
bottom, and each newer one is smaller: the bottom of B shrinks toward the
smallest. Read from top to bottom, B goes from the largest to the smallest.
Within one step of the window the order is random, so B is only *roughly*
sorted; the smaller the step, the better sorted, but the more A has to rotate
to find each number. The step size was tuned by hand:

| Numbers | Step (ranks added on each side) |
|---------|--------------------------------|
| 6 – 16 | 2 |
| 17 – 100 | about 8 |
| 101 – 499 | about 12 |
| 500+ | about 29 |

#### Phase 2: B → A, largest first

Repeat until B is empty: find the largest number of B, bring it to the top of B
the short way (`rb` or `rrb`), and `pa` it. Each number lands on top of the
larger ones pushed before it, so A stays sorted.

**Shortcut:** if the *second largest* number of B is strictly cheaper to reach
than the largest, push it first. The largest is pushed right after (two
shortcuts in a row are not allowed) and lands above it, the wrong way round;
one `sa` fixes the pair. That costs one move and can save many rotations.

#### Example

`./push_swap 5 9 0 7 2 8 4 1 6 3` (here every number equals its rank, which
keeps the trace readable; stacks are written top first). With 10 numbers the
median rank is 4 and the step is 2, so the window starts at ranks 2..6.

```
moves          A                      B
               5 9 0 7 2 8 4 1 6 3    -
-- phase 1, window 2..6 --
pb             9 0 7 2 8 4 1 6 3      5
rra pb         9 0 7 2 8 4 1 6        3 5
rb                                    5 3          3 <= median: sink it
rra pb         9 0 7 2 8 4 1          6 5 3
rra rra pb     1 9 0 7 2 8            4 6 5 3
rb                                    6 5 3 4
rra rra pb     8 1 9 0 7              2 6 5 3 4
rb                                    6 5 3 4 2
-- nothing in 2..6 is left in A: window widens to 0..8 --
pb             1 9 0 7                8 6 5 3 4 2
pb rb          9 0 7                  8 6 5 3 4 2 1
ra pb rb       7 9                    8 6 5 3 4 2 1 0
pb             9                      7 8 6 5 3 4 2 1 0
-- window widens to 0..9 --
pb             -                      9 7 8 6 5 3 4 2 1 0
```

B is now `9 7 8 6 5 3 4 2 1 0`: descending except for two nearby pairs.

```
-- phase 2 --
pa             9                      7 8 6 5 3 4 2 1 0
pa             7 9                    8 6 5 3 4 2 1 0      7 is on top, 8 is not: shortcut
pa sa          7 8 9                  6 5 3 4 2 1 0
pa             6 7 8 9                5 3 4 2 1 0
pa             5 6 7 8 9              3 4 2 1 0
pa             3 5 6 7 8 9            4 2 1 0              shortcut again
pa sa          3 4 5 6 7 8 9          2 1 0
pa pa pa       0 1 2 3 4 5 6 7 8 9    -
```

34 moves in total.

### Results

Moves printed on random inputs (200 runs for 3 and 5 numbers, 100 for 100
and 500):

| Numbers | Average | Worst |
|---------|---------|-------|
| 3 | 1 | 2 |
| 5 | 7 | 10 |
| 100 | 650 | 707 |
| 500 | 5322 | 5525 |

## Code layout

```
includes/push_swap.h      data structures and prototypes
srcs/shared/              used by both programs
  parse.c                   arguments -> array of ints, with validation
  array_utils.c             duplicates check, sortedness check, sort
  stack.c                   create, fill, free a stack
  stack_ops.c               swap, push, rotate, reverse_rotate (silent)
  errors.c                  error_exit, ft_strcmp
srcs/push_swap/
  push_swap.c               main: parse, pick a strategy, sort
  ops_swap_push.c           sa pa pb: the moves, printed
  ops_rotate.c              ra rb rra rrb
  sort_small.c              2, 3, and 4-5 numbers
  sort_utils.c              position helpers, bring_to_top
  sort_big.c                overview of the two phases
  sort_big_to_b.c           phase 1
  sort_big_to_a.c           phase 2
srcs/checker/checker.c    the bonus checker
get_next_line/            reads the checker's moves from stdin
```

A stack is a doubly linked list with pointers to its top and bottom and a size
counter, so every move is O(1) and the size is never recounted.
