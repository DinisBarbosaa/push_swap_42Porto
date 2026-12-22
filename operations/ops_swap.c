/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 22:45:29 by dinis             #+#    #+#             */
/*   Updated: 2026/12/16 15:10:03 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_stack *a)
{
	swap(a);
	a->ops[SA]++;
	write(1, "sa\n", 3);
}

void	sb(t_stack *b)
{
	swap(b);
	b->ops[SB]++;
	write(1, "sb\n", 3);
}

void	ss(t_stack *a, t_stack *b)
{
	swap(a);
	swap(b);
	a->ops[SS]++;
	write(1, "ss\n", 3);
}
