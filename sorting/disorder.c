/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:35:50 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/18 14:55:47 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_mistakes(t_node *node)
{
	t_node	*other;
	int		mistakes;

	mistakes = 0;
	other = node->next;
	while (other)
	{
		if (node->value > other->value)
			mistakes++;
		other = other->next;
	}
	return (mistakes);
}

double	compute_disorder(t_stack *stack)
{
	t_node *node;
	long	mistake;
	long	total_pairs;

	if (stack->size < 2)
		return (0.0);
	mistake = 0;
	node = stack->top;
	while (node)
	{
		mistake += count_mistakes(node);
        node = node->next;
	}
	total_pairs = (long)stack->size * (stack->size - 1) / 2;
	return ((double)mistake / total_pairs);
}
