/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/*
** Iterations grow (faster than linearly) with zoom depth so deep
** zooms keep their detail, while the default view stays fast.
*/
int	compute_max_iter(t_fractal *f)
{
	double	depth;
	int		n;

	n = BASE_ITER + f->iter_bonus;
	if (f->scale < INIT_SCALE)
	{
		depth = log2(INIT_SCALE / f->scale);
		n += (int)(depth * (ITER_PER_ZOOM + 1.5 * depth));
	}
	if (n < 16)
		n = 16;
	if (n > ITER_CAP)
		n = ITER_CAP;
	return (n);
}

/*
** View = center + scale (complex units per pixel): square pixels,
** and zooming keeps the point under the cursor fixed.
*/
void	zoom_to_point(t_fractal *f, double factor, int x, int y)
{
	double	px;
	double	py;

	if (f->scale * factor < MIN_SCALE || f->scale * factor > 1.0)
		return ;
	px = f->cx + (x - WIDTH / 2) * f->scale;
	py = f->cy + (y - HEIGHT / 2) * f->scale;
	f->scale *= factor;
	f->cx = px - (x - WIDTH / 2) * f->scale;
	f->cy = py - (y - HEIGHT / 2) * f->scale;
}

void	pan_with_arrows(t_fractal *f, int keycode)
{
	double	step;

	step = 0.1 * HEIGHT * f->scale;
	if (keycode == KEY_LEFT)
		f->cx -= step;
	else if (keycode == KEY_RIGHT)
		f->cx += step;
	else if (keycode == KEY_UP)
		f->cy -= step;
	else if (keycode == KEY_DOWN)
		f->cy += step;
}

void	reset_view(t_fractal *f)
{
	f->scale = INIT_SCALE;
	f->iter_bonus = 0;
	f->cx = 0.0;
	f->cy = 0.0;
	if (f->type == MANDELBROT)
		f->cx = -0.5;
	else if (f->type == BURNING_SHIP)
	{
		f->cx = -0.45;
		f->cy = -0.5;
	}
}

void	switch_fractal(t_mlx *m, t_type type)
{
	if (m->f.type == type)
		return ;
	m->f.type = type;
	reset_view(&m->f);
}
