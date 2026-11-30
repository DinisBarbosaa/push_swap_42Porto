/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vicarauj <vicarauj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:02:10 by vicarauj          #+#    #+#             */
/*   Updated: 2026/11/30 14:42:49 by vicarauj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	parse_flags(int argc, char **argv, t_flags *flags)
{
	int	i;

	if (!flags || !argv)
		return ;
	i = 1;
	while (i < argc && argv[i][0] == '-')
	{
		if (ft_strcmp(argv[i], "-v") == 0)
			flags->verbose = 1;
		else if (ft_strcmp(argv[i], "-c") == 0)
			flags->color = 1;
		else
			break ;
		i++;
	}
}
