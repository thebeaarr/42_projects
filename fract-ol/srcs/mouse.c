/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/*
** Maps a window pixel to the point it shows in the default
** Mandelbrot view, used to pick a Julia constant with the mouse.
*/
static void	mouse_to_julia_constant(t_complex *c, int x, int y)
{
	c->real = -0.5 + (x - WIDTH / 2) * INIT_SCALE;
	c->imagi = (y - HEIGHT / 2) * INIT_SCALE;
}

/*
** Right click on Mandelbrot opens the matching Julia set
** for the point under the cursor.
*/
static void	open_julia_at_point(t_mlx *m, int x, int y)
{
	m->f.c.real = m->f.cx + (x - WIDTH / 2) * m->f.scale;
	m->f.c.imagi = m->f.cy + (y - HEIGHT / 2) * m->f.scale;
	m->f.julia_follow = 0;
	switch_fractal(m, JULIA);
}

int	on_mouse_press(int button, int x, int y, t_mlx *m)
{
	if (button == 4)
		zoom_to_point(&m->f, 1.0 / ZOOM_FACTOR, x, y);
	else if (button == 5)
		zoom_to_point(&m->f, ZOOM_FACTOR, x, y);
	else if (button == 1)
	{
		m->drag = 1;
		m->mx = x;
		m->my = y;
		return (0);
	}
	else if (button == 3 && m->f.type == MANDELBROT)
		open_julia_at_point(m, x, y);
	else
		return (0);
	request_render(m, 1);
	return (0);
}

int	on_mouse_release(int button, int x, int y, t_mlx *m)
{
	(void)x;
	(void)y;
	if (button == 1)
		m->drag = 0;
	return (0);
}

int	on_mouse_move(int x, int y, t_mlx *m)
{
	if (m->drag)
	{
		m->f.cx -= (x - m->mx) * m->f.scale;
		m->f.cy -= (y - m->my) * m->f.scale;
		m->mx = x;
		m->my = y;
	}
	else if (m->f.type == JULIA && m->f.julia_follow)
		mouse_to_julia_constant(&m->f.c, x, y);
	else
		return (0);
	request_render(m, 1);
	return (0);
}
