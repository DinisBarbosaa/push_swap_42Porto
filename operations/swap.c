/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vicarauj <vicarauj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:16:07 by vicarauj          #+#    #+#             */
/*   Updated: 2026/11/30 12:04:25 by vicarauj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(t_stack *stack)
{
	t_node	*temp;
	t_node	*first;
	t_node	*second;

	if (!stack || !stack->top || !stack->top->next)
		return (NULL);
	first = stack->top;
	second = stack->top->next;
	temp = second->next;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	first->next = temp;
	stack->top = second;
	if (temp)
		temp->prev = first;
	else
		stack->bottom = first;
}
