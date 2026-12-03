/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_exit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 13:24:23 by dinis             #+#    #+#             */
/*   Updated: 2026/12/03 13:35:13 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../push_swap.h"


static void	free_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*next;

	if (!stack)
		return ;
	current = stack->top;
	while (current)
	{
		next = current->next;
		free(current);
		current = next;
	}
	free(stack->moves);
	stack->top = NULL;
	stack->bottom = NULL;
	stack->moves = NULL;
	stack->size = 0;
}

void	error_exit(t_stack *stack_a, t_stack *stack_b)
{
	free_stack(stack_a);
	free_stack(stack_b);
	write(2, "Error\n", 6);
	exit(EXIT_FAILURE);
}