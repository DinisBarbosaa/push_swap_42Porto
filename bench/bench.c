/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 13:57:45 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/16 15:44:28 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static long	bench_total(int *counts)
{
	long	total;
	int		i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
	{
		total += counts[i];
		i++;
	}
	return (total);
}

static void	bench_merge(int *counts, t_stack *a, t_stack *b)
{
	int	i;

	i = 0;
	while (i < OP_COUNT)
	{
		counts[i] = a->ops[i] + b->ops[i];
		i++;
	}
}

static void	bench_line(int *counts, int from, int to)
{
	static const char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr"};

	bench_str("[bench]");
	while (from < to)
	{
		bench_str(" ");
		bench_str(names[from]);
		bench_str(": ");
		bench_nbr(counts[from]);
		from++;
	}
	bench_str("\n");
}

void	print_bench(t_stack *a, t_stack *b, double disorder, const char *strat)
{
	int	counts[OP_COUNT];

	bench_merge(counts, a, b);
	bench_str("[bench] disorder: ");
	bench_percent(disorder);
	bench_str("\n[bench] strategy: ");
	bench_str(strat);
	bench_str("\n[bench] total_ops: ");
	bench_nbr(bench_total(counts));
	bench_str("\n");
	bench_line(counts, SA, RA);
	bench_line(counts, RA, OP_COUNT);
}
