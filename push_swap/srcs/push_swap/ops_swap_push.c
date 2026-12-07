/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap_push.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** The moves push_swap uses, each printed as one line on stdout.
** ss, rr and rrr are never needed by this algorithm, so they only exist
** in the checker.
*/

void	sa(t_stack *a)
{
	swap(a);
	write(1, "sa\n", 3);
}

/* pa: the top of B goes onto A. */
void	pa(t_stack *a, t_stack *b)
{
	push(b, a);
	write(1, "pa\n", 3);
}

/* pb: the top of A goes onto B. */
void	pb(t_stack *a, t_stack *b)
{
	push(a, b);
	write(1, "pb\n", 3);
}
