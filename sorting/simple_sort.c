/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 02:02:01 by sotto             #+#    #+#             */
/*   Updated: 2026/12/16 13:57:02 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	get_max(t_stack *stack)
{
	t_node	*node;
	int		max;

	node = stack->top;
	max = node->value;
	while (node)
	{
		if (node->value > max)
			max = node->value;
		node = node->next;
	}
	return (max);
}

static int	get_min_pos(t_stack *stack)
{
	t_node	*node;
	t_node	*min;
	int		pos;
	int		i;

	node = stack->top;
	min = node;
	pos = 0;
	i = 0;
	while (node)
	{
		if (node->value < min->value)
		{
			min = node;
			pos = i;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

static void	sort_three(t_stack *a)
{
	int	max;

	max = get_max(a);
	if (a->top->value == max)
		ra(a);
	else if (a->top->next->value == max)
		rra(a);
	if (a->top->value > a->top->next->value)
		sa(a);
}

static void	push_min(t_stack *a, t_stack *b)
{
	int	pos;
	int	moves;

	pos = get_min_pos(a);
	if (pos <= a->size / 2)
	{
		while (pos-- > 0)
			ra(a);
	}
	else
	{
		moves = a->size - pos;
		while (moves-- > 0)
			rra(a);
	}
	pb(a, b);
}

void	simple_sort(t_stack *a, t_stack *b)
{
	if (is_sorted(a))
		return ;
	if (a->size == 2)
	{
		sa(a);
		return ;
	}
	while (a->size > 3)
		push_min(a, b);
	sort_three(a);
	while (b->size > 0)
		pa(a, b);
}

