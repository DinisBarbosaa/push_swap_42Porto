/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:50:46 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/18 14:39:29 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	stack_len(t_node *stack)
{
	int	len;

	len = 0;
	while (stack)
	{
		len++;
		stack = stack->next;
	}
	return (len);
}

static void	assign_index(t_stack *a)
{
	t_node	*curr;
	t_node	*other;

	curr = a->top;
	while (curr)
	{
		curr->index = 0;
		other = a->top;
		while (other)
		{
			if (other->value < curr->value)
				curr->index++;
			other = other->next;
		}
		curr = curr->next;
	}
}

static	int	max_bits(int size)
{
	int	max_index;
	int	bits;

	max_index = size - 1;
    bits = 0;
	while ((max_index >> bits) != 0)
		bits++;
	return (bits);
	
}

static void	radix_pass(t_stack *a, t_stack *b, int size, int bit)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if ((a->top->index >> bit) & 1)
			ra(a);
		else
			pb(a, b);
		i++;
	}
	while (b->size > 0)
		pa(a, b);	
}

void	complex_sort(t_stack *a, t_stack *b)
{
	int	size;
	int	bits;
	int	bit;

	size = a->size;
	assign_index(a);
	bits = max_bits(size);
	bit = 0;
	while (bit < bits)
	{
		radix_pass(a, b, size, bit);
		bit++;
	}
}