# fract-ol

An interactive fractal explorer written in C with the MiniLibX (42 school project).
It renders the **Mandelbrot**, **Julia**, **Burning Ship** and **Tricorn** sets with smooth
coloring, mouse-centered zoom down to ~1e-15, drag-to-pan, and progressive rendering that
keeps the window responsive even on very deep zooms.

---

## Table of contents

1. [Build & run](#build--run)
2. [Controls](#controls)
3. [Features](#features)
4. [What was improved](#what-was-improved)
5. [How it works](#how-it-works)
6. [Project layout](#project-layout)
7. [Function reference](#function-reference)
8. [Data structures](#data-structures)
9. [Tuning constants](#tuning-constants)
10. [Notes](#notes)

---

## Build & run

Requirements (Linux): `cc`, `make`, X11 and Xext development headers
(`libx11-dev libxext-dev` on Debian/Ubuntu, `libx11 libxext` on Arch).
The `minilibx-linux/` folder must sit next to the `Makefile`; it is built automatically.

```sh
make                # builds MiniLibX, then ./fractol
make clean          # removes object files
make fclean         # removes object files and the binary
make re             # full rebuild
```

```sh
./fractol mandelbrot
./fractol julia                 # default constant c = -0.70176 - 0.3842i
./fractol julia -0.8 0.156      # custom constant, both parts must be in [-2, 2]
./fractol burning_ship
./fractol tricorn
```

Invalid arguments print the usage and the controls, then exit with status `1`.

## Controls

| Input | Action |
| --- | --- |
| Mouse wheel | Zoom in / out, centered on the cursor |
| `+` / `-` (also keypad) | Zoom in / out, centered on the window |
| Left-click drag | Move the view |
| Arrow keys | Move the view by 10% of the window height |
| Right click (Mandelbrot) | Open the Julia set of the point under the cursor |
| `Space` (Julia) | Toggle "Julia follows the mouse" (the constant `c` tracks the cursor) |
| `1` `2` `3` `4` | Switch to Mandelbrot / Julia / Burning Ship / Tricorn |
| `c` | Next color palette (5 palettes) |
| `q` / `e` | Shift the colors forward / backward |
| `a` | Animate the colors (color cycling) |
| `i` / `u` | Add / remove 20 iterations |
| `r` | Reset the view |
| `h` | Show / hide the on-screen info (HUD) |
| `Esc` or window close button | Quit cleanly |

## Features

- **Four fractals**: Mandelbrot, Julia, Burning Ship and Tricorn, switchable at runtime.
- **Smooth coloring** (continuous iteration count): no visible color bands.
- **5 precomputed cosine palettes**, color shifting and animated color cycling.
- **Deep zoom**: double-precision view down to a scale of 1e-15 per pixel, with square pixels.
- **Automatic iteration depth**: the iteration limit grows as you zoom, so deep views stay
  detailed while the default view stays fast. `i` / `u` adjust it by hand.
- **Mandelbrot → Julia exploration**: right-click any point to open its Julia set, or let the
  Julia constant follow the mouse in real time.
- **HUD**: fractal name, current iteration limit, zoom factor and a key hint line.
- **Progressive rendering**: instant low-res preview, then full-resolution refinement in small
  chunks between input events.
- **Idle at 0% CPU**: the program sleeps when nothing needs to be drawn.

## What was improved

Benchmarks: 800×640 frame, same machine, single thread.

| Scenario | Before | After |
| --- | --- | --- |
| Mandelbrot, default view | 106 ms | ~30–40 ms |
| Burning Ship, default view | 204 ms | ~45 ms |
| First image after zooming / dragging | full frame | **3–4 ms** (preview) |
| Changing palette / shifting colors | full recompute | **0.3 ms** |
| Deep zoom ×1e9 | blocky image (float precision lost after ~1e-6) | 166 ms preview, refines in chunks of ≤ 24 ms |

### Performance

| Problem in the original code | Fix |
| --- | --- |
| `-O3` was only passed to the **linker**, so the C code was compiled without optimization | `-O3 -march=native` moved into `CFLAGS` |
| View bounds stored as `float`: zoom fell apart into big pixels around 1e-6 | View is now `double` center + `scale` (complex units per pixel), usable down to 1e-15 |
| Pixels drawn column by column (`x` outer loop), each through a bounds-checked put-pixel and a division | Rows are written straight into the image buffer, in memory order |
| Fractal chosen by `strcmp` on every frame / pixel | Formula function pointer selected once per frame (`select_formula`) |
| Every Mandelbrot interior pixel ran all iterations | Analytic **cardioid / period-2 bulb test** skips most of the black area; a **periodicity check** exits early for other interior points |
| Each iteration recomputed `zr²` and `zi²` | Squares are reused between iterations |
| Every scroll / key event redrew immediately, so a burst of events queued many renders | Rendering happens in the MiniLibX loop hook, which only runs when the event queue is empty: a burst of events = **one** render |
| The full frame had to finish before the window reacted | **Progressive rendering**: a 4×4-block preview (1/16 of the work), then full-resolution rows under a fixed work budget per step |
| Any color change recomputed the whole fractal | Each pixel's escape value is cached in `mu[]`; recoloring is a lookup table pass |
| — | The loop hook unregisters itself when done, so idle CPU usage is 0% |

### Bugs fixed

- `-O3` placement (see above) and `float` precision loss when zooming.
- Non-square pixels (3×3 region drawn in an 800×640 window): the image was stretched.
- The help text advertised `[Q]`, `[R]` for colors while the code used `q` / `e`.
- Keys only reacted on release (`mlx_key_hook`). They now use `KeyPress`, so holding a key repeats.
- Compiling failed with recent GCC (C23 default): the project and MiniLibX are built with `-std=gnu17`.
- The Makefile did not rebuild objects when the header changed and did not build MiniLibX.

### Code quality

- Every function has a descriptive name (`ktb` → `put_str`, `compare` → `arg_matches`,
  `sq` / `map` → `iterate_quadratic` and the view math, `close_it` → `exit_program`, …).
- Files are organized by responsibility (see below) and follow the 42 Norm limits
  (≤ 25 lines per function, ≤ 5 functions per file, ≤ 80 columns).
- The fractal type is an `enum` instead of a string.

## How it works

### Rendering pipeline

```
 input event ─► change the view ─► request_render(m, 1)   (recompute)
 color event ─► change palette ──► request_render(m, 0)   (recolor only)
                                        │
                                        ▼  registers render_loop_hook
          MiniLibX calls the hook only when the X event queue is empty
                                        │
                                        ▼
 render_loop_hook ─► render_next_step
                       pass 0: coarse preview, 1 sample per 4×4 block
                       pass 1: full-resolution rows until WORK_BUDGET iterations
                       pass 2: done
                  ─► colorize_image   (mu[] ─► palette LUT ─► image buffer)
                  ─► mlx_put_image_to_window + draw_hud
                  ─► if pass 2 and not animating: unregister the hook (sleep)
```

Because a step is bounded, pending mouse and keyboard events are handled between two steps.
Zooming in the middle of a slow refinement restarts from a new preview at once.

### Mapping pixels to the complex plane

The view is a center `(cx, cy)` and a `scale` (complex units per pixel):

```
re = cx + (x - WIDTH  / 2) * scale
im = cy + (y - HEIGHT / 2) * scale
```

Zooming by `factor` keeps the point under the cursor fixed: compute that point, multiply
`scale`, then move the center so the same point lands under the cursor again.

### Escape-time formulas

All formulas iterate until `|z|² > 65536` (a large bailout makes smooth coloring accurate)
or until the iteration limit is reached.

| Fractal | Start | Iteration |
| --- | --- | --- |
| Mandelbrot | `z = 0`, `c = pixel` | `z = z² + c` |
| Julia | `z = pixel`, `c = constant` | `z = z² + c` |
| Burning Ship | `z = 0`, `c = pixel` | `z = (|Re z| + i·|Im z|)² + c` |
| Tricorn | `z = 0`, `c = pixel` | `z = conj(z)² + c` |

### Smooth coloring

For a point that escapes after `n` iterations:

```
mu = sqrt( n + 1 - log2( log|z| ) )
```

The fractional part removes banding. The square root spreads the low values (the outside) over
more colors and keeps deep zooms (thousands of iterations) from turning into noise.
The color is `lut[(mu * COLOR_DENSITY + shift) mod 1024]`, and points inside the set are black.

The palette is a 1024-entry lookup table built once per palette change from
`color(t) = 0.5 - 0.5·cos(2π·(freq·t + phase))` per channel, so `cos()` is never called per pixel.

### Automatic iterations

```
depth    = log2(INIT_SCALE / scale)          # number of 2× zooms
max_iter = BASE_ITER + depth * (ITER_PER_ZOOM + 1.5 * depth) + manual bonus
```

The result is clamped to `[16, ITER_CAP]`. The quadratic term matters: at ×1e9 a linear
formula gave ~1000 iterations and a fully black image, while ~2300 shows the real detail.

## Project layout

```
fract-ol/
├── Makefile
├── README.md
├── includes/
│   └── fractol.h        constants, key codes, types, prototypes
├── srcs/
│   ├── main.c           entry point, window setup, hooks, clean exit
│   ├── parse_args.c     command-line arguments → fractal type / Julia constant
│   ├── parse_number.c   strict string → double conversion for Julia parameters
│   ├── utils.c          small string helpers and the usage text
│   ├── formulas.c       the four escape-time formulas
│   ├── color.c          smooth coloring, palettes, image colorizing
│   ├── render.c         progressive renderer and the render loop hook
│   ├── view.c           zoom, pan, reset, iteration depth, fractal switching
│   ├── keyboard.c       keyboard events
│   ├── mouse.c          mouse events (zoom, drag, Julia picking)
│   └── hud.c            on-screen information overlay
└── minilibx-linux/      MiniLibX (built by the Makefile)
```

## Function reference

`static` functions are private to their file.

### `main.c`
| Function | Role |
| --- | --- |
| `main` | Parses arguments, initializes state and window, registers all event hooks, requests the first render and enters the MiniLibX loop. |
| `init_window` | Creates the MiniLibX connection, the window and the image, and gets the image buffer (exits if the display is not 32 bpp). |
| `exit_program` | Frees the image, window, display and cache buffer, then exits. Used by `Esc` and the window close button. |
| `static init_app_state` | Sets every field to its default, allocates the `mu[]` cache, resets the view and builds the first palette. |

### `parse_args.c`
| Function | Role |
| --- | --- |
| `parse_arguments` | Selects the fractal from `argv[1]`. On invalid input, prints the usage and exits with 1. |
| `static parse_julia_args` | Accepts `julia` or `julia <re> <im>` and stores the constant. |
| `exit_bad_number` | Prints `Error` to stderr and exits with 1 (malformed number). |

### `parse_number.c`
| Function | Role |
| --- | --- |
| `string_to_double` | Strict conversion: optional spaces and sign, digits, optional fraction, nothing else. Rejects values outside `[-2, 2]`. |
| `parse_unsigned_number` | Parses the unsigned part (integer + fraction) and checks the end of the string. |
| `static parse_integer_part` | Reads the digits before the decimal point. |
| `static parse_fractional_part` | Reads the digits after the decimal point (at least one is required). |
| `static check_trailing_chars` | Allows trailing spaces only. Anything else is an error. |

### `utils.c`
| Function | Role |
| --- | --- |
| `put_str` | Writes a string to stdout. |
| `arg_matches` | Returns 1 if an argument equals a name (leading spaces ignored). |
| `print_usage` | Prints the usage line and the list of controls. |

### `formulas.c`
Each `escape_*` function returns the smooth escape value of one point, or `-1` if the point is considered inside the set.

| Function | Role |
| --- | --- |
| `static iterate_quadratic` | Shared `z = z² + c` loop for Mandelbrot and Julia, with squares reuse and periodicity check. |
| `escape_mandelbrot` | Cardioid / bulb test, then `iterate_quadratic` from `z = 0`. |
| `escape_julia` | `iterate_quadratic` from `z = pixel` with the fixed constant `c`. |
| `escape_burning_ship` | Burning Ship iteration (absolute values before squaring). |
| `escape_tricorn` | Tricorn iteration (complex conjugate before squaring). |

### `color.c`
| Function | Role |
| --- | --- |
| `smooth_escape_value` | Turns an iteration count and final `|z|²` into the continuous value `mu`. |
| `build_palette` | Fills the 1024-color lookup table for the current palette. |
| `colorize_image` | Converts the cached `mu[]` values into pixels using the lookup table and the color shift. |
| `static get_palette_params` | Frequency and phase of each RGB channel for palette 0–4. |
| `static set_rgb_triplet` | Small helper that sets three doubles at once. |

### `render.c`
| Function | Role |
| --- | --- |
| `request_render` | Schedules a redraw: `recompute = 1` restarts the fractal computation, `0` only recolors. |
| `static render_loop_hook` | Runs when the event queue is empty: advances animation, renders one step, colors, displays, then sleeps when done. |
| `static render_next_step` | Pass 0: coarse preview. Pass 1: full-resolution rows under `WORK_BUDGET`. |
| `static compute_row` | Computes one row (or one row of `step × step` blocks) into `mu[]`, and returns the work done. |
| `static select_formula` | Returns the `escape_*` function for the current fractal type. |

### `view.c`
| Function | Role |
| --- | --- |
| `compute_max_iter` | Iteration limit for the current zoom depth plus the manual bonus. |
| `zoom_to_point` | Zooms by a factor while keeping the given pixel fixed (clamped between 1e-15 and 1). |
| `pan_with_arrows` | Moves the view with the arrow keys. |
| `reset_view` | Default center and scale for the current fractal, and clears the iteration bonus. |
| `switch_fractal` | Changes the fractal type and resets the view. |

### `keyboard.c`
| Function | Role |
| --- | --- |
| `on_key_press` | Keyboard entry point: quit, iteration changes, then view keys (recompute) or style keys (recolor). |
| `static handle_view_keys` | Zoom, pan, reset and fractal switching. Returns 1 if the key was used. |
| `static handle_style_keys` | Palette, color shift, animation, HUD and Julia mouse-follow. Returns 1 if the key was used. |

### `mouse.c`
| Function | Role |
| --- | --- |
| `on_mouse_press` | Wheel zoom, starts a drag (left), or opens a Julia set (right, on Mandelbrot). |
| `on_mouse_release` | Ends a drag. |
| `on_mouse_move` | Pans while dragging, or updates the Julia constant in mouse-follow mode. |
| `static open_julia_at_point` | Switches to Julia using the complex point under the cursor as `c`. |
| `static mouse_to_julia_constant` | Maps the cursor to a point of the default Mandelbrot view (the Julia constant in follow mode). |

### `hud.c`
| Function | Role |
| --- | --- |
| `draw_hud` | Draws the fractal name, iteration limit, zoom factor and the key hint line. |
| `static hud_text` | Draws one line of text with a dark shadow for readability. |
| `static hud_label` | Draws `label + number` (for example `iterations: 2317`). |
| `static write_number` | Writes a non-negative number into a buffer (no `printf` needed). |
| `static fractal_name` | Display name of a fractal type. |

## Data structures

```c
t_complex   { real, imagi }                    a complex number
t_type      MANDELBROT | JULIA | BURNING_SHIP | TRICORN
t_fractal   type          current fractal
            cx, cy, scale view center and complex units per pixel
            c             Julia constant
            iter_bonus    manual iteration adjustment (i / u)
            palette       palette index 0..4
            shift         color offset in the lookup table
            julia_follow  Julia constant follows the mouse
t_data      img, addr, bpp, line, endian       the MiniLibX image
t_mlx       mlx, win      MiniLibX handles
            data, f       image and fractal state
            lut[1024]     precomputed palette colors
            mu            cached smooth value per pixel (float, -1 = inside)
            fn, max       formula and iteration limit of the current render
            pass, row     progressive render state (0 preview, 1 refining, 2 done)
            drag, mx, my  left-button drag state
            animate, hud  toggles
t_escape    double (*)(t_fractal *, double re, double im, int max)
```

## Tuning constants

All constants are in `includes/fractol.h`.

| Constant | Default | Meaning |
| --- | --- | --- |
| `WIDTH`, `HEIGHT` | 800, 640 | Window size |
| `INIT_SCALE` | 0.005 | Complex units per pixel at zoom ×1 |
| `MIN_SCALE` | 1e-15 | Deepest zoom (double precision limit) |
| `ZOOM_FACTOR` | 1.25 | Zoom per wheel step / key press |
| `BASE_ITER` | 80 | Iterations at zoom ×1 |
| `ITER_PER_ZOOM` | 30 | Linear iteration growth per 2× zoom (plus a quadratic term) |
| `ITER_CAP` | 8000 | Hard iteration limit |
| `BAILOUT_SQ` | 65536 | Escape radius squared |
| `PALETTE_SIZE`, `PALETTE_COUNT` | 1024, 5 | Lookup table size, number of palettes |
| `COLOR_DENSITY` | 60 | How fast colors cycle with `mu` |
| `COARSE` | 4 | Preview block size in pixels |
| `WORK_BUDGET` | 4 000 000 | Iterations per refinement step (lower = more responsive, more steps) |

## Notes

- **Threads**: the subject does not allow `pthread`, so rendering is single-threaded. Splitting
  the rows across threads would add a further ~6–8× on an 8-core machine.
- **`-march=native`** optimizes for the CPU that compiles the program. Remove it from `CFLAGS`
  if the binary must run on another machine.
- **`-std=gnu17`** is required with recent GCC versions (C23 default): MiniLibX declares its
  callbacks as `int (*)()`, which C23 reads as "takes no arguments".
