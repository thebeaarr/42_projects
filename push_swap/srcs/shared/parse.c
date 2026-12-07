/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Turns the program arguments into an array of ints.
**
** Numbers may come one per argument or several per argument:
**     ./push_swap 3 2 1      ./push_swap "3 2 1"      ./push_swap "3 2" 1
**
** A number is an optional '+' or '-' followed by at least one digit, and it
** must fit in an int. Numbers are separated by whitespace. Anything else
** (letters, "1-2", a lone "-", an empty or blank argument, an overflow)
** makes parse_args return NULL: the caller prints "Error".
*/

static int	is_space(char c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}

static int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

/*
** Reads the number at *cursor, stores it in *out and moves *cursor past it.
** Returns 0 if the text there is not a valid int.
**
** For a negative number the magnitude may reach INT_MAX + 1 (INT_MIN), so
** the limit is INT_MAX + 1 when sign is -1 and INT_MAX when it is +1.
*/
static int	read_number(const char **cursor, int *out)
{
	const char	*s;
	long		magnitude;
	int			sign;

	s = *cursor;
	sign = 1;
	if (*s == '+' || *s == '-')
		if (*s++ == '-')
			sign = -1;
	if (!is_digit(*s))
		return (0);
	magnitude = 0;
	while (is_digit(*s))
	{
		magnitude = magnitude * 10 + (*s++ - '0');
		if (magnitude > (long)INT_MAX + (sign == -1))
			return (0);
	}
	if (*s && !is_space(*s))
		return (0);
	*out = (int)(sign * magnitude);
	*cursor = s;
	return (1);
}

/*
** Reads every number of one argument into values, starting at values[*n].
** If values is NULL it only counts them. Returns 0 if the argument holds an
** invalid number or no number at all.
*/
static int	read_arg(const char *arg, int *values, int *n)
{
	int	number;
	int	found;

	found = 0;
	while (*arg)
	{
		if (is_space(*arg))
		{
			arg++;
			continue ;
		}
		if (!read_number(&arg, &number))
			return (0);
		if (values)
			values[*n] = number;
		(*n)++;
		found = 1;
	}
	return (found);
}

/*
** Two passes over the arguments: the first validates and counts, so the
** array can be allocated at the right size; the second fills it.
*/
int	*parse_args(int argc, char **argv, int *count)
{
	int	*values;
	int	i;

	*count = 0;
	i = 0;
	while (++i < argc)
		if (!read_arg(argv[i], NULL, count))
			return (NULL);
	values = malloc(sizeof(int) * *count);
	if (!values)
		return (NULL);
	*count = 0;
	i = 0;
	while (++i < argc)
		read_arg(argv[i], values, count);
	return (values);
}
