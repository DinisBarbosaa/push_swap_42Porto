/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 22:43:56 by dinis             #+#    #+#             */
/*   Updated: 2026/12/16 15:08:30 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack *a)
{
	rotate(a);
	a->ops[RA]++;
	write(1, "ra\n", 3);
}

void	rb(t_stack *b)
{
	rotate(b);
	b->ops[RB]++;
	write(1, "rb\n", 3);
}

void	rr(t_stack *a, t_stack *b)
{
	rotate(a);
	rotate(b);
	a->ops[RR]++;
	write(1, "rr\n", 3);
}
