/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/*
** Continuous (smooth) iteration count: removes the color banding.
** The sqrt spreads low counts (the outside) over more of the palette
** and keeps deep zooms (thousands of iterations) from looking noisy.
*/
double	smooth_escape_value(int iters, double r2)
{
	double	mu;

	mu = iters + 1.0 - log(0.5 * log(r2)) / LN2;
	if (mu < 0.0)
		mu = 0.0;
	return (sqrt(mu));
}

static void	set_rgb_triplet(double *v, double a, double b, double c)
{
	v[0] = a;
	v[1] = b;
	v[2] = c;
}

/*
** Cosine palettes: color(t) = 0.5 - 0.5 * cos(2pi * (freq * t + phase)).
** Integer frequencies keep the palette seamless when it wraps around.
*/
static void	get_palette_params(int p, double *freq, double *phase)
{
	set_rgb_triplet(freq, 1.0, 1.0, 1.0);
	if (p == 0)
		set_rgb_triplet(phase, 0.00, 0.10, 0.20);
	else if (p == 1)
		set_rgb_triplet(phase, 0.00, 0.33, 0.67);
	else if (p == 2)
	{
		set_rgb_triplet(freq, 1.0, 1.0, 2.0);
		set_rgb_triplet(phase, 0.50, 0.20, 0.25);
	}
	else if (p == 3)
		set_rgb_triplet(phase, 0.80, 0.90, 0.30);
	else
	{
		set_rgb_triplet(freq, 2.0, 1.0, 1.0);
		set_rgb_triplet(phase, 0.30, 0.20, 0.20);
	}
}

/*
** Precompute the whole palette once (cos() is never called per pixel).
*/
void	build_palette(t_mlx *m)
{
	double	freq[3];
	double	phase[3];
	double	t;
	int		ch[3];
	int		i;

	get_palette_params(m->f.palette, freq, phase);
	i = -1;
	while (++i < PALETTE_SIZE)
	{
		t = (double)i / PALETTE_SIZE;
		ch[0] = (int)(255.0 * (0.5 - 0.5 * cos(6.28318530718
						* (freq[0] * t + phase[0]))));
		ch[1] = (int)(255.0 * (0.5 - 0.5 * cos(6.28318530718
						* (freq[1] * t + phase[1]))));
		ch[2] = (int)(255.0 * (0.5 - 0.5 * cos(6.28318530718
						* (freq[2] * t + phase[2]))));
		m->lut[i] = (ch[0] << 16) | (ch[1] << 8) | ch[2];
	}
}

void	colorize_image(t_mlx *m)
{
	unsigned int	*row;
	float			*mu;
	int				x;
	int				y;

	y = -1;
	while (++y < HEIGHT)
	{
		row = (unsigned int *)(m->data.addr + y * m->data.line);
		mu = m->mu + y * WIDTH;
		x = -1;
		while (++x < WIDTH)
		{
			if (mu[x] < 0.0f)
				row[x] = 0x000000;
			else
				row[x] = m->lut[((int)(mu[x] * COLOR_DENSITY) + m->f.shift)
					& (PALETTE_SIZE - 1)];
		}
	}
}
