/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:11:28 by dinis             #+#    #+#             */
/*   Updated: 2026/12/18 14:21:21 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_stack	stack_a;
	t_stack	stack_b;
	t_flags	flags;
	int		first;
	double	disorder;

	if (argc < 2)
		return (0);
	stack_init(&stack_a);
	stack_init(&stack_b);
	first = parse_flags(argc, argv, &flags);
	if (first >= argc)
		return (0);
	parse_args(argc - (first - 1), argv + (first - 1), &stack_a, &stack_b);
	disorder = compute_disorder(&stack_a);
	if (!is_sorted(&stack_a))
		run_sort(&stack_a, &stack_b, &flags);
	if (flags.bench)
		print_bench(&stack_a, &stack_b, disorder, "Adaptive");
	free_stack(&stack_a);
	free_stack(&stack_b);
	return (0);
}
