/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:11:28 by dinis             #+#    #+#             */
/*   Updated: 2026/12/03 14:12:05 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_stack	stack_a;
	t_stack	stack_b;

	stack_a.top = NULL;
	stack_a.bottom = NULL;
	stack_a.size = 0;
	stack_a.moves = NULL;
	stack_b.top = NULL;
	stack_b.bottom = NULL;
	stack_b.size = 0;
	stack_b.moves = NULL;
	if (argc < 2)
		return (0);
	parse_args(argc, argv, &stack_a, &stack_b);
	return (0);
}
