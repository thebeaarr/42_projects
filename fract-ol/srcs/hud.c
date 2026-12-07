/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static char	*fractal_name(t_type type)
{
	if (type == MANDELBROT)
		return ("Mandelbrot");
	if (type == JULIA)
		return ("Julia");
	if (type == BURNING_SHIP)
		return ("Burning Ship");
	return ("Tricorn");
}

static int	write_number(char *buf, long n)
{
	char	tmp[24];
	int		len;
	int		i;

	len = 0;
	if (n == 0)
		tmp[len++] = '0';
	while (n > 0)
	{
		tmp[len++] = '0' + n % 10;
		n /= 10;
	}
	i = 0;
	while (len > 0)
		buf[i++] = tmp[--len];
	buf[i] = '\0';
	return (i);
}

/*
** Text with a 1px dark shadow so it stays readable on bright areas.
*/
static void	hud_text(t_mlx *m, int y, char *s)
{
	mlx_string_put(m->mlx, m->win, 11, y + 1, 0x000000, s);
	mlx_string_put(m->mlx, m->win, 10, y, 0xFFFFFF, s);
}

static void	hud_label(t_mlx *m, int y, char *label, long n)
{
	char	buf[64];
	int		i;

	i = 0;
	while (label[i] && i < 32)
	{
		buf[i] = label[i];
		i++;
	}
	write_number(buf + i, n);
	hud_text(m, y, buf);
}

void	draw_hud(t_mlx *m, int max)
{
	double	zoom;

	zoom = INIT_SCALE / m->f.scale;
	hud_text(m, 20, fractal_name(m->f.type));
	hud_label(m, 36, "iterations: ", max);
	if (zoom < 1e15)
		hud_label(m, 52, "zoom: x", (long)zoom);
	if (m->f.type == JULIA && m->f.julia_follow)
		hud_text(m, 68, "julia: following mouse (space to lock)");
	hud_text(m, HEIGHT - 12,
		"1-4 fractal | c palette | a animate | i/u iter | r reset | h hud");
}
