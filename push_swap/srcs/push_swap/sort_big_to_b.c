/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_big_to_b.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Phase 1 of the big sort: move every number from A to B, one window of
** ranks at a time. See sort_big.c for why this leaves B nearly sorted.
*/

/*
** The window starts at middle - step .. middle + step and grows by step on
** each side every time it runs out of numbers. The input is thus cut into
** about "chunks" slices of "step" ranks. The chunk counts were tuned by
** hand: a smaller step keeps B better sorted (cheaper phase 2) but makes A
** rotate more to find each number (dearer phase 1).
**
**     numbers   chunks       step
**     6..16     size / 2     2
**     17..100   size / 8     about 8
**     101..499  size / 12    about 12
**     500+      size / 28    about 29
*/
static void	init_window(t_window *window, int size)
{
	int	chunks;

	if (size <= 16)
		chunks = size / 2;
	else if (size <= 100)
		chunks = size / 8;
	else if (size < 500)
		chunks = size / 12;
	else
		chunks = size / 28;
	window->middle = size / 2 - 1;
	window->step = size / chunks;
	window->low = window->middle - window->step;
	if (window->low < 0)
		window->low = 0;
	window->high = window->middle + window->step;
	if (window->high > size - 1)
		window->high = size - 1;
}

static void	widen_window(t_window *window, int size)
{
	window->low -= window->step;
	if (window->low < 0)
		window->low = 0;
	window->high += window->step;
	if (window->high > size - 1)
		window->high = size - 1;
}

/*
** Each turn: find the number of A in the window that is cheapest to bring
** to the top, bring it there and push it to B. If it is in the lower half
** (rank <= middle), rotate B so it sinks to the bottom; the upper half
** stays on top. When the window has no number left in A, widen it. Once
** the window covers every rank it always finds one, so the loop ends.
*/
void	push_chunks_to_b(t_stack *a, t_stack *b, const int *sorted)
{
	t_window	window;
	int			size;
	int			pos;

	size = a->size;
	init_window(&window, size);
	while (a->size > 0)
	{
		pos = cheapest_in_range(a, sorted[window.low], sorted[window.high]);
		if (pos == -1)
		{
			widen_window(&window, size);
			continue ;
		}
		bring_to_top(a, pos, 'a');
		pb(a, b);
		if (b->top->value <= sorted[window.middle])
			rb(b);
	}
}
