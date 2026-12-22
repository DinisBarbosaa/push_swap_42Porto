/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:39:58 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/22 17:26:32 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	get_global_rank(t_stack *a, t_stack *b, int value)
{
	t_node	*curr;
	int		rank;

	rank = 0;
	curr = a->top;
	while (curr)
	{
		if (curr->value < value)
			rank++;
		curr = curr->next;
	}
	curr = b->top;
	while (curr)
	{
		if (curr->value < value)
			rank++;
		curr = curr->next;
	}
	return (rank);
}

static int	get_max_pos(t_stack *b)
{
	t_node	*curr;
	int		max;
	int		pos;
	int		i;

	curr = b->top;
	max = curr->value;
	pos = 0;
	i = 0;
	while (curr)
	{
		if (curr->value > max)
		{
			max = curr->value;
			pos = i;
		}
		curr = curr->next;
		i++;
	}
	return (pos);
}

static void	push_chunks_to_b(t_stack *a, t_stack *b, int range)
{
	int	i;
	int	rank;

	i = 0;
	while (a->size > 0)
	{
		rank = get_global_rank(a, b, a->top->value);
		if (rank <= i)
		{
			pb(a, b);
			rb(b);
			i++;
		}
		else if (rank <= i + range)
		{
			pb(a, b);
			i++;
		}
		else
			ra(a);
	}
}

static void	push_max_to_a(t_stack *a, t_stack *b)
{
	int	pos;
	int	moves;

	while (b->size > 0)
	{
		pos = get_max_pos(b);
		if (pos <= b->size / 2)
		{
			while (pos-- > 0)
				rb(b);
		}
		else
		{
			moves = b->size - pos;
			while (moves-- > 0)
				rrb(b);
		}
		pa(a, b);
	}
}

void	medium_sort(t_stack *a, t_stack *b)
{
	int	range;
	int	root;

	if (is_sorted(a))
		return ;
	if (a->size <= 5)
	{
		simple_sort(a, b);
		return ;
	}
	root = 1;
	while (root <= (a->size - 1) / root)
		root++;
	range = (root * 3 + 1) / 2;
	push_chunks_to_b(a, b, range);
	push_max_to_a(a, b);
}
