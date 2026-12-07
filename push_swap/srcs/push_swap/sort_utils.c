/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Positions count from the top of a stack: the top is 0, the bottom is
** size - 1.
**
** To bring the element at pos to the top there are two ways:
**     pos         rotations          (ra / rb)
**     size - pos  reverse rotations  (rra / rrb)
** In the upper half of the stack rotating is cheaper, in the lower half
** reverse rotating is. This returns the cheaper count.
*/
int	moves_to_top(int pos, int size)
{
	if (pos <= size / 2)
		return (pos);
	return (size - pos);
}

/*
** Brings the element at pos to the top of the stack the cheaper way,
** printing the moves. name says which stack it is: 'a' or 'b'.
*/
void	bring_to_top(t_stack *stack, int pos, char name)
{
	int	moves;

	moves = moves_to_top(pos, stack->size);
	while (moves-- > 0)
	{
		if (pos <= stack->size / 2 && name == 'a')
			ra(stack);
		else if (pos <= stack->size / 2)
			rb(stack);
		else if (name == 'a')
			rra(stack);
		else
			rrb(stack);
	}
}

/*
** Returns the position of the smallest value.
*/
int	position_of_min(const t_stack *stack)
{
	t_node	*node;
	int		pos;
	int		min_pos;
	int		min;

	node = stack->top;
	pos = 0;
	min_pos = 0;
	min = INT_MAX;
	while (node)
	{
		if (node->value < min)
		{
			min = node->value;
			min_pos = pos;
		}
		node = node->next;
		pos++;
	}
	return (min_pos);
}

/*
** Returns the position of the element with low <= value <= high that is
** cheapest to bring to the top, or -1 if there is none.
**
** Only two candidates can be the cheapest: the first match from the top
** (reached with rotations) and the first match from the bottom (reached
** with reverse rotations). The top one wins ties.
*/
int	cheapest_in_range(const t_stack *stack, int low, int high)
{
	t_node	*node;
	int		from_top;
	int		from_bottom;

	node = stack->top;
	from_top = 0;
	while (node && (node->value < low || node->value > high))
	{
		node = node->next;
		from_top++;
	}
	if (!node)
		return (-1);
	node = stack->bottom;
	from_bottom = stack->size - 1;
	while (node->value < low || node->value > high)
	{
		node = node->prev;
		from_bottom--;
	}
	if (from_top <= stack->size - from_bottom)
		return (from_top);
	return (from_bottom);
}
