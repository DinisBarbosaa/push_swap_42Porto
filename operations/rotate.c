/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:16:04 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/03 13:25:06 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	rotate(t_stack *stack)
{
	t_node	*temp;

	if (!stack || !stack->top || !stack->top->next)
		return ;
	temp = stack->top;
	stack->top = stack->top->next;
	stack->top->prev = NULL;
	temp->next = NULL;
	temp->prev = stack->bottom;
	stack->bottom->next = temp;
	stack->bottom = temp;
}
