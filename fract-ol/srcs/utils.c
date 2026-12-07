/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 21:17:05 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	put_str(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write(1, &str[i], 1);
		i++;
	}
}

/*
** Returns 1 when the argument equals `name` (leading spaces ignored).
*/
int	arg_matches(char *arg, char *name)
{
	while (*arg == ' ')
		arg++;
	while (*arg && *name && *arg == *name)
	{
		arg++;
		name++;
	}
	return (*arg == '\0' && *name == '\0');
}

void	print_usage(void)
{
	put_str("Usage: ./fractol <mandelbrot | julia [re im] | burning_ship"
		" | tricorn>\n  julia constants must be in [-2, 2]\n\n");
	put_str("Controls:\n"
		"  mouse wheel / + -   zoom (towards cursor)\n"
		"  left drag / arrows  move\n"
		"  right click         Mandelbrot -> Julia of that point\n"
		"  space               Julia: follow mouse on/off\n"
		"  1 2 3 4             switch fractal\n");
	put_str("  c                   next color palette\n"
		"  q / e               shift colors\n"
		"  a                   animate colors\n"
		"  i / u               more / fewer iterations\n"
		"  r                   reset view\n"
		"  h                   toggle HUD\n"
		"  ESC                 quit\n");
}
