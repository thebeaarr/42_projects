/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_big.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** The sort used for 6 numbers or more. It works in two phases.
** README.md walks through it with a picture of each phase.
**
** Phase 1, A -> B (sort_big_to_b.c): empty A into B so that B ends up
** roughly sorted, largest on top.
**   - Start with a window of ranks around the median.
**   - Push to B every number of A whose rank is in the window, cheapest
**     one first. A number at or below the median is then rotated to the
**     bottom of B (rb); a number above it stays on top.
**   - When no number of A is in the window, widen it on both sides.
**   Because the window grows outward from the median, the large numbers
**   pile up on top of B in increasing order (each newer one is larger)
**   and the small ones pile up at the bottom in decreasing order (each
**   newer one is smaller). Read from top to bottom, B goes from the
**   largest to the smallest: sorted in descending order, up to the
**   disorder inside one window step.
**
** Phase 2, B -> A (sort_big_to_a.c): bring the largest number of B back to
** the top of A, again and again. A fills up from the largest down, so it
** ends up sorted. Since B is nearly sorted, the largest number is always
** close to the top or to the bottom of B, which keeps rotations cheap.
** One shortcut: if the second largest is cheaper to reach, it is pushed
** first, the largest right after it, and an sa puts the two in order.
**
** sorted is the input sorted ascending: sorted[rank] is the number of that
** rank.
*/
void	sort_big(t_stack *a, t_stack *b, const int *sorted)
{
	push_chunks_to_b(a, b, sorted);
	push_back_to_a(a, b);
}
