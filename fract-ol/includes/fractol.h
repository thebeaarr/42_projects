/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "../minilibx-linux/mlx.h"
# include <math.h>
# include <stdlib.h>
# include <unistd.h>

# define WIDTH 800
# define HEIGHT 640
# define INIT_SCALE 0.005
# define MIN_SCALE 1e-15
# define BASE_ITER 80
# define ITER_PER_ZOOM 30
# define ITER_CAP 8000
# define ZOOM_FACTOR 1.25
# define BAILOUT_SQ 65536.0
# define LN2 0.69314718055994530942
# define PALETTE_SIZE 1024
# define PALETTE_COUNT 5
# define COLOR_DENSITY 60.0
# define COARSE 4
# define WORK_BUDGET 4000000

# define KEY_ESC 65307
# define KEY_LEFT 65361
# define KEY_UP 65362
# define KEY_RIGHT 65363
# define KEY_DOWN 65364
# define KEY_PLUS 61
# define KEY_MINUS 45
# define KEY_KP_PLUS 65451
# define KEY_KP_MINUS 65453

typedef enum e_type
{
	MANDELBROT,
	JULIA,
	BURNING_SHIP,
	TRICORN
}	t_type;

typedef struct s_complex
{
	double	real;
	double	imagi;
}	t_complex;

typedef struct s_fractal
{
	t_type		type;
	double		cx;
	double		cy;
	double		scale;
	t_complex	c;
	int			iter_bonus;
	int			palette;
	int			shift;
	int			julia_follow;
}	t_fractal;

typedef struct s_data
{
	void	*img;
	char	*addr;
	int		bpp;
	int		line;
	int		endian;
}	t_data;

typedef double	(*t_escape)(t_fractal *f, double re, double im, int max);

/*
** pass 0: coarse preview needed, 1: refining rows, 2: done.
** mu caches the smooth escape value of every pixel, so color changes
** never recompute the fractal.
*/
typedef struct s_mlx
{
	void			*mlx;
	void			*win;
	t_data			data;
	t_fractal		f;
	unsigned int	lut[PALETTE_SIZE];
	float			*mu;
	t_escape		fn;
	int				max;
	int				pass;
	int				row;
	int				drag;
	int				mx;
	int				my;
	int				animate;
	int				hud;
}	t_mlx;

/* parsing / utils */
void			put_str(char *str);
int				arg_matches(char *arg, char *name);
void			print_usage(void);
void			parse_arguments(t_mlx *m, int ac, char **av);
double			string_to_double(char *str);
double			parse_unsigned_number(char *str, int i);
void			exit_bad_number(void);

/* setup */
void			init_window(t_mlx *m);
int				exit_program(t_mlx *m);

/* fractal formulas: return smooth escape value, or -1 when inside */
double			escape_mandelbrot(t_fractal *f, double cr, double ci, int max);
double			escape_julia(t_fractal *f, double re, double im, int max);
double			escape_burning_ship(t_fractal *f, double cr, double ci,
					int max);
double			escape_tricorn(t_fractal *f, double cr, double ci, int max);

/* colors */
double			smooth_escape_value(int iters, double r2);
void			build_palette(t_mlx *m);
void			colorize_image(t_mlx *m);

/* rendering */
int				compute_max_iter(t_fractal *f);
void			request_render(t_mlx *m, int recompute);
void			draw_hud(t_mlx *m, int max);

/* view */
void			zoom_to_point(t_fractal *f, double factor, int x, int y);
void			pan_with_arrows(t_fractal *f, int keycode);
void			reset_view(t_fractal *f);
void			switch_fractal(t_mlx *m, t_type type);

/* events */
int				on_key_press(int keycode, t_mlx *m);
int				on_mouse_press(int button, int x, int y, t_mlx *m);
int				on_mouse_release(int button, int x, int y, t_mlx *m);
int				on_mouse_move(int x, int y, t_mlx *m);

#endif
