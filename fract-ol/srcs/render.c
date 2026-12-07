/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static t_escape	select_formula(t_type type)
{
	if (type == JULIA)
		return (escape_julia);
	if (type == BURNING_SHIP)
		return (escape_burning_ship);
	if (type == TRICORN)
		return (escape_tricorn);
	return (escape_mandelbrot);
}

/*
** Computes one row, sampling every `step` pixels and filling the
** step x step block with the sample (step 1 = full resolution).
** Returns the number of iterations spent, used as a work budget.
*/
static long	compute_row(t_mlx *m, int y, int step)
{
	double	im;
	double	mu;
	long	work;
	int		x;
	int		k;

	im = m->f.cy + (y + step / 2 - HEIGHT / 2) * m->f.scale;
	work = 0;
	x = 0;
	while (x < WIDTH)
	{
		mu = m->fn(&m->f, m->f.cx + (x + step / 2 - WIDTH / 2)
				* m->f.scale, im, m->max);
		work += m->max;
		if (mu >= 0.0)
			work += (long)mu - m->max;
		k = -1;
		while (++k < step * step)
			if (x + k % step < WIDTH && y + k / step < HEIGHT)
				m->mu[(y + k / step) * WIDTH + x + k % step] = (float)mu;
		x += step;
	}
	return (work);
}

/*
** Pass 0 draws a 1/16 cost preview instantly. Pass 1 then refines
** full-resolution rows, a bounded amount of work per call, so input
** events are still handled in between on very deep zooms.
*/
static void	render_next_step(t_mlx *m)
{
	long	work;
	int		y;

	if (m->pass == 0)
	{
		m->fn = select_formula(m->f.type);
		m->max = compute_max_iter(&m->f);
		y = 0;
		while (y < HEIGHT)
		{
			compute_row(m, y, COARSE);
			y += COARSE;
		}
		m->pass = 1;
		m->row = 0;
		return ;
	}
	work = 0;
	while (m->pass == 1 && work < WORK_BUDGET)
	{
		work += compute_row(m, m->row, 1);
		if (++m->row == HEIGHT)
			m->pass = 2;
	}
}

/*
** MiniLibX only calls the loop hook when the X event queue is empty,
** so a burst of scroll / motion events collapses into ONE update.
** When everything is done the hook removes itself, so the program
** sleeps in XNextEvent instead of burning 100% CPU.
*/
static int	render_loop_hook(t_mlx *m)
{
	if (m->animate)
		m->f.shift = (m->f.shift + 2) & (PALETTE_SIZE - 1);
	if (m->pass < 2)
		render_next_step(m);
	colorize_image(m);
	mlx_put_image_to_window(m->mlx, m->win, m->data.img, 0, 0);
	if (m->hud)
		draw_hud(m, m->max);
	if (m->pass == 2 && !m->animate)
		mlx_loop_hook(m->mlx, NULL, NULL);
	return (0);
}

/*
** recompute = 1: the view changed, the fractal must be recomputed.
** recompute = 0: only colors / overlay changed, reuse cached values.
*/
void	request_render(t_mlx *m, int recompute)
{
	if (recompute)
		m->pass = 0;
	mlx_loop_hook(m->mlx, render_loop_hook, m);
}
