/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Returns a new empty stack, or NULL if malloc fails.
*/
t_stack	*stack_new(void)
{
	t_stack	*stack;

	stack = malloc(sizeof(t_stack));
	if (!stack)
		return (NULL);
	stack->top = NULL;
	stack->bottom = NULL;
	stack->size = 0;
	return (stack);
}

/*
** Builds a stack holding values[0] on top and values[count - 1] at the
** bottom: the order the numbers were given on the command line.
** Returns NULL (and frees everything) if any malloc fails.
*/
t_stack	*stack_from_array(const int *values, int count)
{
	t_stack	*stack;
	t_node	*node;
	int		i;

	stack = stack_new();
	if (!stack)
		return (NULL);
	i = 0;
	while (i < count)
	{
		node = malloc(sizeof(t_node));
		if (!node)
			return (stack_free(stack), NULL);
		node->value = values[i++];
		node->next = NULL;
		node->prev = stack->bottom;
		if (stack->bottom)
			stack->bottom->next = node;
		else
			stack->top = node;
		stack->bottom = node;
		stack->size++;
	}
	return (stack);
}

/*
** Frees every node, then the stack itself. Accepts NULL.
*/
void	stack_free(t_stack *stack)
{
	t_node	*node;
	t_node	*next;

	if (!stack)
		return ;
	node = stack->top;
	while (node)
	{
		next = node->next;
		free(node);
		node = next;
	}
	free(stack);
}

/*
** Returns 1 if the values go up from the top to the bottom.
*/
int	stack_is_sorted(const t_stack *stack)
{
	t_node	*node;

	node = stack->top;
	while (node && node->next)
	{
		if (node->value > node->next->value)
			return (0);
		node = node->next;
	}
	return (1);
}
