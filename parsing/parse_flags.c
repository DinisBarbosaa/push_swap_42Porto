/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:02:10 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/18 14:37:37 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int  set_strategy(const char *arg, t_flags *f)
{
    if (!ft_strcmp(arg, "--simple"))
        f->strategy = SIMPLE;
    else if (!ft_strcmp(arg, "--medium"))
        f->strategy = MEDIUM;
    else if (!ft_strcmp(arg, "--complex"))
        f->strategy = COMPLEX;
    else if (!ft_strcmp(arg, "--adaptive"))
        f->strategy = ADAPTIVE;
    else
        return (0);
    return (1);
}

static int  set_bench(const char *arg, t_flags *f)
{
    if (!ft_strcmp(arg, "--bench"))
        f->bench = 1;
    else
        return (set_strategy(arg, f));
    return (1);
}

int parse_flags(int argc, char **argv, t_flags *flags)
{
    int i;

    flags->verbose = 0;
    flags->color = 0;
    flags->bench = 0;
    flags->strategy = ADAPTIVE;
    i = 1;
    while (i < argc && set_bench(argv[i], flags))
        i++;
    return (i);
}