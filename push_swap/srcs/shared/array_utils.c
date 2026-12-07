/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Returns 1 if the same number appears twice. Compares every pair: O(n^2),
** which is nothing next to the sorting itself.
*/
int	has_duplicates(const int *values, int count)
{
	int	i;
	int	j;

	i = 0;
	while (i < count - 1)
	{
		j = i + 1;
		while (j < count)
		{
			if (values[i] == values[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

/*
** Returns 1 if the numbers are already in ascending order.
*/
int	is_sorted_array(const int *values, int count)
{
	int	i;

	i = 0;
	while (i < count - 1)
	{
		if (values[i] > values[i + 1])
			return (0);
		i++;
	}
	return (1);
}

/*
** Sorts the array in place, ascending (insertion sort).
**
** The big sort uses the sorted array as a table of ranks: sorted[r] is the
** number of rank r, i.e. the (r + 1)th smallest number of the input.
*/
void	sort_array(int *values, int count)
{
	int	i;
	int	j;
	int	current;

	i = 1;
	while (i < count)
	{
		current = values[i];
		j = i - 1;
		while (j >= 0 && values[j] > current)
		{
			values[j + 1] = values[j];
			j--;
		}
		values[j + 1] = current;
		i++;
	}
}
