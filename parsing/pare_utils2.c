/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pare_utils2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:42:49 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/03 15:59:30 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_putnbr(int n)
{
	long	nbr;
	char	i;

	nbr = n;
	if (nbr < 0)
	{
		write (1, "-", 1);
		nbr = -nbr;
	}
	if (nbr >= 10)
		ft_putnbr(nbr / 10);
	i = (nbr % 10) + '0';
	write (1, &i, 1);
}

int is_valid_number(char *arg)
{
	int	i;
	if (!arg || !arg[0])
		return (0);
	i = 0;
	if (arg[i] == '-' || arg[i] == '+')
	{
		ft_isdigit(arg[i]);
	}
	
}

static int	add_to_stack(t_stack *stack,int value)
{
	
}

int process_arg(t_stack *stack, t_stack *stack_b, char *arg)
{
	
}
