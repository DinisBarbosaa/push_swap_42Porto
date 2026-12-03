/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:16:07 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/03 14:05:33 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	swap(t_stack *stack)
{
	t_node	*temp;
	t_node	*first;
	t_node	*second;

	if (!stack || !stack->top || !stack->top->next)
		return ; // nao podemos retornar NULL e uma void funct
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
