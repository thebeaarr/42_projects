/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	init_window(t_mlx *m)
{
	m->mlx = mlx_init();
	if (!m->mlx)
		exit(EXIT_FAILURE);
	m->win = mlx_new_window(m->mlx, WIDTH, HEIGHT, "fract-ol");
	if (!m->win)
		exit(EXIT_FAILURE);
	m->data.img = mlx_new_image(m->mlx, WIDTH, HEIGHT);
	if (!m->data.img)
		exit(EXIT_FAILURE);
	m->data.addr = mlx_get_data_addr(m->data.img, &m->data.bpp,
			&m->data.line, &m->data.endian);
	if (!m->data.addr || m->data.bpp != 32)
	{
		put_str("Error: unsupported display (need 32 bpp).\n");
		exit_program(m);
	}
}

int	exit_program(t_mlx *m)
{
	if (m->data.img)
		mlx_destroy_image(m->mlx, m->data.img);
	mlx_destroy_window(m->mlx, m->win);
	mlx_destroy_display(m->mlx);
	free(m->mlx);
	free(m->mu);
	exit(0);
	return (0);
}

static void	init_app_state(t_mlx *m)
{
	m->f.iter_bonus = 0;
	m->f.palette = 0;
	m->f.shift = 0;
	m->f.julia_follow = 0;
	m->pass = 0;
	m->max = BASE_ITER;
	m->drag = 0;
	m->mx = 0;
	m->my = 0;
	m->animate = 0;
	m->hud = 1;
	m->data.img = NULL;
	m->mu = malloc(sizeof(float) * WIDTH * HEIGHT);
	if (!m->mu)
		exit(EXIT_FAILURE);
	reset_view(&m->f);
	build_palette(m);
}

int	main(int ac, char **av)
{
	t_mlx	m;

	parse_arguments(&m, ac, av);
	init_app_state(&m);
	init_window(&m);
	mlx_hook(m.win, 17, 1L << 17, exit_program, &m);
	mlx_hook(m.win, 2, 1L << 0, on_key_press, &m);
	mlx_hook(m.win, 4, 1L << 2, on_mouse_press, &m);
	mlx_hook(m.win, 5, 1L << 3, on_mouse_release, &m);
	mlx_hook(m.win, 6, 1L << 6, on_mouse_move, &m);
	request_render(&m, 1);
	mlx_loop(m.mlx);
	return (0);
}
