/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 14:34:51 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/18 14:34:52 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	run_sort(t_stack *a, t_stack *b, t_flags *f)
{
	if (f->strategy == SIMPLE)
		simple_sort(a, b);
	else if (f->strategy == MEDIUM)
		medium_sort(a, b);
	else if (f->strategy == COMPLEX)
		complex_sort(a, b);
	else
		adaptive_sort(a, b);
}