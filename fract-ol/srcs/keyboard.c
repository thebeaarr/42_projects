/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyboard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:40:00 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static int	handle_view_keys(int key, t_mlx *m)
{
	if (key == KEY_PLUS || key == KEY_KP_PLUS)
		zoom_to_point(&m->f, 1.0 / ZOOM_FACTOR, WIDTH / 2, HEIGHT / 2);
	else if (key == KEY_MINUS || key == KEY_KP_MINUS)
		zoom_to_point(&m->f, ZOOM_FACTOR, WIDTH / 2, HEIGHT / 2);
	else if (key >= KEY_LEFT && key <= KEY_DOWN)
		pan_with_arrows(&m->f, key);
	else if (key == 'r')
		reset_view(&m->f);
	else if (key >= '1' && key <= '4')
		switch_fractal(m, (t_type)(key - '1'));
	else
		return (0);
	return (1);
}

static int	handle_style_keys(int key, t_mlx *m)
{
	if (key == 'c')
	{
		m->f.palette = (m->f.palette + 1) % PALETTE_COUNT;
		build_palette(m);
	}
	else if (key == 'q')
		m->f.shift = (m->f.shift + 32) & (PALETTE_SIZE - 1);
	else if (key == 'e')
		m->f.shift = (m->f.shift - 32) & (PALETTE_SIZE - 1);
	else if (key == ' ')
		m->f.julia_follow = !m->f.julia_follow;
	else if (key == 'a')
		m->animate = !m->animate;
	else if (key == 'h')
		m->hud = !m->hud;
	else
		return (0);
	return (1);
}

int	on_key_press(int keycode, t_mlx *m)
{
	if (keycode == KEY_ESC)
		exit_program(m);
	if (keycode == 'i' || keycode == 'u')
	{
		if (keycode == 'i')
			m->f.iter_bonus += 20;
		else if (compute_max_iter(&m->f) > 16)
			m->f.iter_bonus -= 20;
		request_render(m, 1);
	}
	else if (handle_view_keys(keycode, m))
		request_render(m, 1);
	else if (handle_style_keys(keycode, m))
		request_render(m, 0);
	return (0);
}
