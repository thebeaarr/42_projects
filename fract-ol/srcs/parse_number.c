/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_number.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 18:46:17 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 21:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static double	parse_integer_part(char *str, int *i)
{
	double	result;

	result = 0.0;
	while (str[*i] >= '0' && str[*i] <= '9')
	{
		result = result * 10 + (str[*i] - '0');
		(*i)++;
	}
	return (result);
}

static double	parse_fractional_part(char *str, int *i, double result)
{
	double	fraction;

	fraction = 1.0;
	if (str[*i] == '.')
	{
		(*i)++;
		if (!(str[*i] >= '0' && str[*i] <= '9'))
			exit_bad_number();
		while (str[*i] >= '0' && str[*i] <= '9')
		{
			result = result * 10 + (str[*i] - '0');
			fraction *= 10.0;
			(*i)++;
		}
	}
	return (result / fraction);
}

static void	check_trailing_chars(char *str, int *i)
{
	while (str[*i] == ' ' || (str[*i] >= 9 && str[*i] <= 13))
		(*i)++;
	if (str[*i] != '\0')
		exit_bad_number();
}

double	parse_unsigned_number(char *str, int i)
{
	double	result;

	result = parse_integer_part(str, &i);
	result = parse_fractional_part(str, &i, result);
	check_trailing_chars(str, &i);
	return (result);
}

double	string_to_double(char *str)
{
	double	result;
	int		sign;
	int		i;

	result = 0.0;
	sign = 1;
	i = 0;
	if (!str || str[i] == '\0')
		exit_bad_number();
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!(str[i] >= '0' && str[i] <= '9'))
		exit_bad_number();
	result = parse_unsigned_number(str, i) * sign;
	if (result > 2.0 || result < -2.0)
		exit_bad_number();
	return (result);
}
