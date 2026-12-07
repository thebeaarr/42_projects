/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_big_to_a.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Phase 2 of the big sort: move everything back from B to A, largest
** first, so A is built sorted from the bottom up.
*/

/*
** Returns the position of the largest value, ignoring the element at
** skip_pos (pass -1 to ignore nothing). If every element is ignored,
** returns 0.
*/
static int	position_of_largest(const t_stack *stack, int skip_pos)
{
	t_node	*node;
	t_node	*largest;
	int		largest_pos;
	int		pos;

	node = stack->top;
	largest = NULL;
	largest_pos = 0;
	pos = 0;
	while (node)
	{
		if (pos != skip_pos && (!largest || node->value > largest->value))
		{
			largest = node;
			largest_pos = pos;
		}
		node = node->next;
		pos++;
	}
	return (largest_pos);
}

/*
** Finds where the largest and second largest numbers of B are, and how
** many moves bring each of them to the top. If B holds a single number,
** the "second largest" is that same number.
*/
static void	find_candidates(const t_stack *b, t_candidates *c)
{
	c->largest_pos = position_of_largest(b, -1);
	c->second_pos = position_of_largest(b, c->largest_pos);
	c->largest_cost = moves_to_top(c->largest_pos, b->size);
	c->second_cost = moves_to_top(c->second_pos, b->size);
}

/*
** One turn pushes one number to A: normally the largest of B.
**
** Shortcut: when the second largest is strictly cheaper to reach, push it
** first. The next turn then has to push the largest (took_second forbids
** two shortcuts in a row). It lands above the second largest, the wrong
** way round, and the sa after the pa fixes that. Example, with 9 and 10
** already in A and 7, 8 the two largest of B, 7 being nearer the top:
**
**     pa (7)    A = 7 9 10
**     pa (8)    A = 8 7 9 10
**     sa        A = 7 8 9 10
**
** That costs one extra move (the sa) but can save many rotations of B.
*/
void	push_back_to_a(t_stack *a, t_stack *b)
{
	t_candidates	c;
	int				took_second;

	took_second = 0;
	while (b->size > 0)
	{
		find_candidates(b, &c);
		took_second = !took_second && c.second_cost < c.largest_cost;
		if (took_second)
			bring_to_top(b, c.second_pos, 'b');
		else
			bring_to_top(b, c.largest_pos, 'b');
		pa(a, b);
		if (a->top->next && a->top->value > a->top->next->value)
			sa(a);
	}
}
