/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlakhdar <mlakhdar@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 02:24:54 by mlakhdar          #+#    #+#             */
/*   Updated: 2026/12/07 12:00:00 by mlakhdar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

/*
** A stack is a doubly linked list. The first node is the top of the stack:
** "push" and "swap" act on it, "rotate" moves it to the bottom.
**
**   top -> [ 4 ] <-> [ 1 ] <-> [ 7 ] <- bottom
**
** next points one step toward the bottom, prev one step toward the top.
** size is kept up to date by the four basic operations, so reading it
** never walks the list.
*/
typedef struct s_node
{
	int				value;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
}	t_stack;

/*
** Phase 1 of the big sort (A -> B) only pushes the numbers whose rank lies
** inside a window of ranks. Ranks are indexes in the sorted array of the
** input: rank 0 is the smallest number.
**
**   middle      the median rank; it never moves
**   step        how many ranks the window grows by, on each side
**   low, high   the window: ranks low..high (both included)
*/
typedef struct s_window
{
	int	middle;
	int	step;
	int	low;
	int	high;
}	t_window;

/*
** Phase 2 of the big sort (B -> A) looks at the two largest numbers of B.
** For each one: its position from the top of B, and its cost, the number
** of rb or rrb needed to bring it to the top.
*/
typedef struct s_candidates
{
	int	largest_pos;
	int	largest_cost;
	int	second_pos;
	int	second_cost;
}	t_candidates;

/* ---------------- shared by push_swap and checker ---------------------- */

/* srcs/shared/parse.c */
int		*parse_args(int argc, char **argv, int *count);

/* srcs/shared/array_utils.c */
int		has_duplicates(const int *values, int count);
int		is_sorted_array(const int *values, int count);
void	sort_array(int *values, int count);

/* srcs/shared/stack.c */
t_stack	*stack_new(void);
t_stack	*stack_from_array(const int *values, int count);
void	stack_free(t_stack *stack);
int		stack_is_sorted(const t_stack *stack);

/* srcs/shared/stack_ops.c: the four moves, silent */
void	swap(t_stack *stack);
void	push(t_stack *from, t_stack *to);
void	rotate(t_stack *stack);
void	reverse_rotate(t_stack *stack);

/* srcs/shared/errors.c */
void	error_exit(int *values, t_stack *a, t_stack *b);
int		ft_strcmp(const char *s1, const char *s2);

/* ---------------- push_swap only -------------------------------------- */

/* srcs/push_swap/ops_*.c: the moves, printed to stdout */
void	sa(t_stack *a);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);

/* srcs/push_swap/sort_small.c */
void	sort_two(t_stack *a);
void	sort_three(t_stack *a);
void	sort_up_to_five(t_stack *a, t_stack *b);

/* srcs/push_swap/sort_utils.c */
int		moves_to_top(int pos, int size);
void	bring_to_top(t_stack *stack, int pos, char name);
int		position_of_min(const t_stack *stack);
int		cheapest_in_range(const t_stack *stack, int low, int high);

/* srcs/push_swap/sort_big*.c */
void	sort_big(t_stack *a, t_stack *b, const int *sorted);
void	push_chunks_to_b(t_stack *a, t_stack *b, const int *sorted);
void	push_back_to_a(t_stack *a, t_stack *b);

#endif
