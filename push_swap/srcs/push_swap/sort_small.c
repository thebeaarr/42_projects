/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_two(t_stack *a)
{
	if (a->top->value > a->top->next->value)
		sa(a);
}

/*
** Three numbers have six orders. Writing them as top, middle, bottom with
** 1 the smallest and 3 the largest, each one is solved in at most 2 moves:
**
**     1 2 3   already sorted
**     2 1 3   sa
**     3 2 1   sa rra
**     3 1 2   ra
**     1 3 2   rra sa
**     2 3 1   rra
*/
void	sort_three(t_stack *a)
{
	int	top;
	int	middle;
	int	bottom;

	top = a->top->value;
	middle = a->top->next->value;
	bottom = a->bottom->value;
	if (top > middle && middle < bottom && top < bottom)
		sa(a);
	else if (top > middle && middle > bottom)
	{
		sa(a);
		rra(a);
	}
	else if (top > middle && middle < bottom)
		ra(a);
	else if (top < middle && middle > bottom && top < bottom)
	{
		rra(a);
		sa(a);
	}
	else if (top < middle && middle > bottom)
		rra(a);
}

/*
** For 4 or 5 numbers: move the smallest to B until 3 are left in A, sort
** those 3, then bring the small ones back. B received them smallest
** first, so the last pushed (the larger) comes back first, and each pa
** lands a number smaller than everything already in A: A stays sorted.
*/
void	sort_up_to_five(t_stack *a, t_stack *b)
{
	while (a->size > 3)
	{
		bring_to_top(a, position_of_min(a), 'a');
		pb(a, b);
	}
	sort_three(a);
	while (b->size > 0)
		pa(a, b);
}
