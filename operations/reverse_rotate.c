/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vicarauj <vicarauj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:16:00 by vicarauj          #+#    #+#             */
/*   Updated: 2026/11/30 13:08:02 by vicarauj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
