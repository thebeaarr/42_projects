/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	exit_bad_number(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

static int	parse_julia_args(t_mlx *m, int ac, char **av)
{
	if (ac != 2 && ac != 4)
		return (0);
	if (ac == 4)
	{
		m->f.c.real = string_to_double(av[2]);
		m->f.c.imagi = string_to_double(av[3]);
	}
	m->f.type = JULIA;
	return (1);
}

void	parse_arguments(t_mlx *m, int ac, char **av)
{
	int	ok;

	m->f.c.real = -0.70176;
	m->f.c.imagi = -0.3842;
	ok = (ac == 2);
	if (ac >= 2 && arg_matches(av[1], "julia"))
		ok = parse_julia_args(m, ac, av);
	else if (ok && arg_matches(av[1], "mandelbrot"))
		m->f.type = MANDELBROT;
	else if (ok && arg_matches(av[1], "burning_ship"))
		m->f.type = BURNING_SHIP;
	else if (ok && arg_matches(av[1], "tricorn"))
		m->f.type = TRICORN;
	else
		ok = 0;
	if (!ok)
	{
		put_str("Error: Invalid arguments.\n");
		print_usage();
		exit(1);
	}
}
