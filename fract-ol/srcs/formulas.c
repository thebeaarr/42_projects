/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   formulas.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/*
** z = z^2 + c, shared by Mandelbrot and Julia.
** Squares are reused between iterations, and a cheap periodicity check
** (z coming back to a saved value) exits early for interior points.
*/
static double	iterate_quadratic(t_complex z, t_complex c, int max)
{
	double		r2;
	double		i2;
	t_complex	old;
	int			i;

	r2 = z.real * z.real;
	i2 = z.imagi * z.imagi;
	old = z;
	i = 0;
	while (i < max && r2 + i2 <= BAILOUT_SQ)
	{
		z.imagi = 2.0 * z.real * z.imagi + c.imagi;
		z.real = r2 - i2 + c.real;
		r2 = z.real * z.real;
		i2 = z.imagi * z.imagi;
		if (z.real == old.real && z.imagi == old.imagi)
			return (-1.0);
		if ((++i & 31) == 0)
			old = z;
	}
	if (i == max)
		return (-1.0);
	return (smooth_escape_value(i, r2 + i2));
}

/*
** Points inside the main cardioid or the period-2 bulb never escape:
** skip them analytically (this is most of the black area).
*/
double	escape_mandelbrot(t_fractal *f, double cr, double ci, int max)
{
	t_complex	z;
	t_complex	c;
	double		q;

	(void)f;
	q = (cr - 0.25) * (cr - 0.25) + ci * ci;
	if (q * (q + (cr - 0.25)) <= 0.25 * ci * ci
		|| (cr + 1.0) * (cr + 1.0) + ci * ci <= 0.0625)
		return (-1.0);
	z.real = 0.0;
	z.imagi = 0.0;
	c.real = cr;
	c.imagi = ci;
	return (iterate_quadratic(z, c, max));
}

double	escape_julia(t_fractal *f, double re, double im, int max)
{
	t_complex	z;

	z.real = re;
	z.imagi = im;
	return (iterate_quadratic(z, f->c, max));
}

double	escape_burning_ship(t_fractal *f, double cr, double ci, int max)
{
	double	zr;
	double	zi;
	double	r2;
	double	i2;
	int		i;

	(void)f;
	zr = 0.0;
	zi = 0.0;
	r2 = 0.0;
	i2 = 0.0;
	i = -1;
	while (++i < max && r2 + i2 <= BAILOUT_SQ)
	{
		zi = fabs(2.0 * zr * zi) + ci;
		zr = r2 - i2 + cr;
		r2 = zr * zr;
		i2 = zi * zi;
	}
	if (i == max)
		return (-1.0);
	return (smooth_escape_value(i, r2 + i2));
}

double	escape_tricorn(t_fractal *f, double cr, double ci, int max)
{
	double	zr;
	double	zi;
	double	r2;
	double	i2;
	int		i;

	(void)f;
	zr = 0.0;
	zi = 0.0;
	r2 = 0.0;
	i2 = 0.0;
	i = -1;
	while (++i < max && r2 + i2 <= BAILOUT_SQ)
	{
		zi = -2.0 * zr * zi + ci;
		zr = r2 - i2 + cr;
		r2 = zr * zr;
		i2 = zi * zi;
	}
	if (i == max)
		return (-1.0);
	return (smooth_escape_value(i, r2 + i2));
}
