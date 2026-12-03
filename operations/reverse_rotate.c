/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:16:00 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/03 13:25:10 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	reverse_rotate(t_stack *stack)
{
	t_node	*temp;

	if (!stack || !stack->bottom || !stack->top->next || !stack->top)
		return ;
	temp = stack->bottom;
	stack->bottom = temp->prev;
	stack->bottom->next = NULL;
	temp->prev = NULL;
	temp->next = stack->top;
	stack->top->prev = temp;
	stack->top = temp;
}
