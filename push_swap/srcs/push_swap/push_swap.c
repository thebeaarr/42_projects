/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Picks a strategy by the number of elements:
**     2      at most one sa
**     3      a fixed answer for each of the 6 orders (2 moves at most)
**     4, 5   park the smallest in B, sort 3, bring them back
**     6+     the two-phase big sort (sort_big.c)
*/
static void	sort_stack(t_stack *a, t_stack *b, const int *sorted)
{
	if (a->size == 2)
		sort_two(a);
	else if (a->size == 3)
		sort_three(a);
	else if (a->size <= 5)
		sort_up_to_five(a, b);
	else
		sort_big(a, b, sorted);
}

/*
** push_swap: prints a list of moves that sorts the given numbers.
**
**   1. Parse the arguments. Invalid input or a duplicate: print "Error".
**   2. Already sorted: print nothing.
**   3. Load the numbers into stack A; B starts empty.
**   4. Sort.
**
** The big sort needs the numbers in sorted order to know each number's
** rank. Once A is built the input array is not needed any more, so it is
** sorted in place and reused for that.
*/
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
	if (is_sorted_array(values, count))
		return (free(values), 0);
	a = stack_from_array(values, count);
	b = stack_new();
	if (!a || !b)
		error_exit(values, a, b);
	sort_array(values, count);
	sort_stack(a, b, values);
	free(values);
	stack_free(a);
	stack_free(b);
	return (0);
}
