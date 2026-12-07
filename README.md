# 42_projects

My projects from the 42 Common Core, all written in C, following the 42 Norm
(≤ 25 lines per function, ≤ 5 functions per file, no forbidden libc functions).
They go from rewriting parts of the C library to graphics, Unix signals,
sorting algorithms and multithreading.

| Project | Folder | Topic | Output |
| --- | --- | --- | --- |
| [Libft](#libft) | [`libft/`](libft) | Re-implementing the C standard library | `libft.a` |
| [ft_printf](#ft_printf) | [`prinft/`](prinft) | Variadic functions, formatted output | `libftprintf.a` |
| [get_next_line](#get_next_line) | [`gcl/`](gcl) | File descriptors, static variables, buffered reads | source files |
| [minitalk](#minitalk) | [`minitalk/`](minitalk) | Unix signals, inter-process communication | `server`, `client` |
| [push_swap](#push_swap) | [`push_swap/`](push_swap) | Sorting algorithms, complexity | `push_swap`, `checker` |
| [fract-ol](#fract-ol) | [`fract-ol/`](fract-ol) | Computer graphics, complex numbers | `fractol` |
| [Philosophers](#philosophers) | [`philosophers/philo/`](philosophers/philo) | Threads, mutexes, race conditions | `philo` |

All projects build with `cc -Wall -Wextra -Werror` and the usual Makefile rules:
`make`, `make clean`, `make fclean`, `make re` (and `make bonus` where there is one).

---

## Libft

My own C library, reused in later projects. It has 34 functions, plus 9 linked list functions in the bonus:

- **libc functions**: `ft_strlen`, `ft_memcpy`, `ft_memmove`, `ft_strlcpy`,
  `ft_strlcat`, `ft_strchr`, `ft_strnstr`, `ft_atoi`, `ft_calloc`, `ft_strdup`,
  the `ft_is*` / `ft_to*` character functions, and more.
- **Extra string helpers**: `ft_substr`, `ft_strjoin`, `ft_strtrim`, `ft_split`,
  `ft_itoa`, `ft_strmapi`, `ft_striteri`, and the `ft_put*_fd` output functions.
- **Bonus, linked lists**: `ft_lstnew`, `ft_lstadd_front`, `ft_lstadd_back`,
  `ft_lstsize`, `ft_lstlast`, `ft_lstdelone`, `ft_lstclear`, `ft_lstiter`,
  `ft_lstmap`.

```sh
cd libft
make            # libft.a
make bonus      # adds the linked list functions
```

## ft_printf

A re-implementation of `printf`, built as a static library. It walks the format
string, writes plain characters as they are, and reads the next argument with
`va_arg` for each conversion. Like the real one, it returns the number of
characters printed, or `-1` on a write error.

| Conversion | Prints |
| --- | --- |
| `%c` | a character |
| `%s` | a string (`(null)` for a NULL pointer) |
| `%p` | a pointer, in hexadecimal with a `0x` prefix |
| `%d` / `%i` | a signed decimal integer |
| `%u` | an unsigned decimal integer |
| `%x` / `%X` | an unsigned integer in lowercase / uppercase hexadecimal |
| `%%` | a percent sign |

```sh
cd prinft
make            # libftprintf.a
cc main.c libftprintf.a
```

## get_next_line

`char *get_next_line(int fd)` returns the next line of a file descriptor,
newline included, and `NULL` at the end of the file or on error. Calling it in
a loop reads a file line by line.

A `static` buffer keeps what was read past the end of the current line, so the
next call starts from there instead of losing it. The function reads
`BUFFER_SIZE` bytes at a time until the buffer holds a `\n` (or the file ends),
cuts out the line, and keeps the rest.

The **bonus** version keeps one buffer per file descriptor (up to 1024), so it
can read from several files in turn without mixing their lines.

```sh
cd gcl
cc -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
cc -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c
```

There is no Makefile: the subject asks for the source files only. A copy of
get_next_line is reused by push_swap's checker.

## minitalk

A client sends a text message to a server using only two Unix signals,
`SIGUSR1` and `SIGUSR2`.

- The **server** prints its PID, then waits for signals.
- The **client** takes the server's PID and a message. It sends each character
  as 8 signals, one per bit: `SIGUSR1` for a 0, `SIGUSR2` for a 1.
- The server's signal handler rebuilds each character bit by bit in `static`
  variables and prints it once 8 bits have arrived.

**Bonus:** the server reads the client's PID from `siginfo_t` (`SA_SIGINFO`).
When the client sends the final `\0`, the server signals back and the client
prints a confirmation that the message was received.

```sh
cd minitalk
make                         # server, client
make bonus                   # server_bonus, client_bonus

./server                     # PID SERVER IS: 4242
./client 4242 "Hello there"  # in another terminal
```

## push_swap

Sort a list of integers using two stacks and 11 allowed moves (`sa`, `pb`, `ra`,
`rra`, …), printing as few moves as possible.

- 2 to 5 numbers are sorted with hand-made rules (at most 10 moves for 5).
- Bigger inputs use a two-phase algorithm: push the numbers to stack B through a
  window of ranks that grows outward from the median, so B ends up almost
  sorted, then bring them back to A largest first.
- About **650 moves** on average for 100 numbers and **5300** for 500.
- **Bonus:** `checker` reads moves on stdin, plays them and prints `OK` or `KO`.

```sh
cd push_swap
make && make bonus
ARG="5 9 0 7 2 8 4 1 6 3"; ./push_swap $ARG | ./checker $ARG    # OK
```

The full explanation, with a step-by-step example, is in
[push_swap/README.md](push_swap/README.md).

## fract-ol

An interactive fractal explorer built with the MiniLibX (X11). It draws the
**Mandelbrot**, **Julia**, **Burning Ship** and **Tricorn** sets.

- Smooth coloring with 5 palettes, color shifting and color cycling.
- Zoom toward the mouse down to a scale of about 1e-15, drag to move the view.
- The iteration count grows automatically as you zoom.
- Right-click a point of the Mandelbrot set to open its Julia set, or make the
  Julia constant follow the mouse.
- Progressive rendering: a fast low-resolution preview, then full resolution in
  small chunks, so the window stays responsive. 0% CPU when idle.

```sh
cd fract-ol
make
./fractol mandelbrot
./fractol julia -0.8 0.156
./fractol burning_ship
```

Needs the X11 and Xext development headers. Controls, benchmarks and the
details of the renderer are in [fract-ol/README.md](fract-ol/README.md).

## Philosophers

The dining philosophers problem, solved with threads and mutexes.

N philosophers sit around a table with one fork between each pair. A
philosopher needs both forks next to them to eat, then sleeps, then thinks. If
one goes too long without eating, they die and the simulation stops. The goal
is to keep everyone alive without data races or deadlocks.

- Each philosopher is a thread and each fork is a mutex.
- Odd-numbered philosophers start slightly later, so neighbors do not all grab
  their first fork at once.
- A monitor thread checks how long ago each philosopher last ate and stops the
  simulation when one dies.
- Every shared value (last meal time, stop flag, output) is protected by a
  mutex, so the log lines never overlap.

```sh
cd philosophers/philo
make
# ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [meals_each]
./philo 5 800 200 200
./philo 5 800 200 200 7    # stops once every philosopher has eaten 7 times
```

Each state change is printed as `<timestamp_ms> <philosopher> <action>`, for
example `200 3 is eating`.
