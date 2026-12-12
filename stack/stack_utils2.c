/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:51:17 by dinis             #+#    #+#             */
/*   Updated: 2026/12/11 23:51:53 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	get_max(t_stack *s)
{
	t_node	*node;
	int		max;

	node = s->top;
	max = node->value;
	while (node)
	{
		if (node->value > max)
			max = node->value;
		node = node->next;
	}
	return (max);
}

int	get_min_pos(t_stack *s)
{
	t_node	*node;
	int		min;
	int		pos;
	int		i;

	node = s->top;
	min = node->value;
	pos = 0;
	i = 0;
	while (node)
	{
		if (node->value < min)
		{
			min = node->value;
			pos = i;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

int	is_sorted(t_stack *s)
{
	t_node	*node;

	node = s->top;
	while (node && node->next)
	{
		if (node->value > node->next->value)
			return (0);
		node = node->next;
	}
	return (1);
}