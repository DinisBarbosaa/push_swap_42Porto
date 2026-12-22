/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 13:58:00 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/22 02:35:14 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bench_str(const char *s)
{
	write(2, s, ft_strlen(s));
}

void	bench_nbr(long n)
{
	char	c;

	if (n >= 10)
		bench_nbr(n / 10);
	c = '0' + n % 10;
	write(2, &c, 1);
}

void	bench_percent(double disorder)
{
	long	scaled;

	scaled = (long)(disorder * 10000 + 0.5);
	bench_nbr(scaled / 100);
	bench_str(".");
	if (scaled % 100 < 10)
		bench_str("0");
	bench_nbr(scaled % 100);
	bench_str("%");
}
