/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../get_next_line/get_next_line.h"
#include "push_swap.h"

/*
** checker (bonus): reads moves from stdin, one per line, applies them to
** the numbers given as arguments, then prints OK if A is sorted and B is
** empty, KO otherwise. An unknown move or invalid input prints "Error".
**
**     ./push_swap 3 1 2 | ./checker 3 1 2
*/

static int	apply_swap_or_push(const char *move, t_stack *a, t_stack *b)
{
	if (!ft_strcmp(move, "sa\n"))
		swap(a);
	else if (!ft_strcmp(move, "sb\n"))
		swap(b);
	else if (!ft_strcmp(move, "ss\n"))
	{
		swap(a);
		swap(b);
	}
	else if (!ft_strcmp(move, "pa\n"))
		push(b, a);
	else if (!ft_strcmp(move, "pb\n"))
		push(a, b);
	else
		return (0);
	return (1);
}

static int	apply_rotation(const char *move, t_stack *a, t_stack *b)
{
	if (!ft_strcmp(move, "ra\n"))
		rotate(a);
	else if (!ft_strcmp(move, "rb\n"))
		rotate(b);
	else if (!ft_strcmp(move, "rr\n"))
	{
		rotate(a);
		rotate(b);
	}
	else if (!ft_strcmp(move, "rra\n"))
		reverse_rotate(a);
	else if (!ft_strcmp(move, "rrb\n"))
		reverse_rotate(b);
	else if (!ft_strcmp(move, "rrr\n"))
	{
		reverse_rotate(a);
		reverse_rotate(b);
	}
	else
		return (0);
	return (1);
}

/*
** Applies every move read from stdin. On an unknown move, frees
** everything and exits with "Error".
*/
static void	run_moves(t_stack *a, t_stack *b)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (!apply_swap_or_push(line, a, b) && !apply_rotation(line, a, b))
		{
			free(line);
			error_exit(NULL, a, b);
		}
		free(line);
		line = get_next_line(0);
	}
}

int	main(int argc, char **argv)
{
	int		*values;
	int		count;
	t_stack	*a;
	t_stack	*b;

	if (argc < 2)
		return (0);
	values = parse_args(argc, argv, &count);
	if (!values || has_duplicates(values, count))
		error_exit(values, NULL, NULL);
	a = stack_from_array(values, count);
	b = stack_new();
	free(values);
	if (!a || !b)
		error_exit(NULL, a, b);
	run_moves(a, b);
	if (b->size == 0 && stack_is_sorted(a))
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	stack_free(a);
	stack_free(b);
	return (0);
}
