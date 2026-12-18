/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 02:33:43 by sotto             #+#    #+#             */
/*   Updated: 2026/12/18 13:16:55 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdbool.h>
# include <stdlib.h>
# include <stdio.h>
# include <limits.h>
# include <unistd.h>

# define SIMPLE_LIMIT 0.2
# define MEDIUM_LIMIT 0.5
# define MAX_INT 2147483647
# define MIN_INT -2147483648

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT
}	t_op;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef struct s_flags
{
	int	        verbose;
	int	        color;
	int	        bench;
    t_strategy	strategy;
}	t_flags;

typedef struct s_moves
{
	int	ra;
	int	rb;
	int	rra;
	int	rrb;
}	t_moves;

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
	t_moves	*moves;
	int		ops[OP_COUNT];
}	t_stack;

void	swap(t_stack *stack);
void	push(t_stack *from, t_stack *to);
void	rotate(t_stack *stack);
void	reverse_rotate(t_stack *stack);

int		ft_isdigit(char c);
size_t  ft_strlen(const char *s);
void	bench_nbr(long n);
void	bench_percent(double disorder);
int		ft_strcmp(const char *s1, const char *s2);
char	*ft_strdup(const char *s);
char	*ft_substr(const char *s, unsigned int start, size_t len);
long	ft_atol(const char *s);
char	**ft_split(char const *s, char c);
void	free_split(char **split);
int		parse_flags(int argc, char **argv, t_flags *flags);
void	parse_args(int argc, char **argv, t_stack *stack, t_stack *stack_b);
void	error_exit(t_stack *stack_a, t_stack *stack_b);

void	stack_init(t_stack *stack);
t_node	*new_node(int value);
void	add_back(t_stack *stack, t_node *node);
void	free_stack(t_stack *stack);
int		has_duplicate(t_stack *stack, int value);
int		is_sorted(t_stack *stack);
double	compute_disorder(t_stack *stack);

void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);

void	bench_str(const char *s);
void	bench_nbr(long n);
void	bench_percent(double disorder);
void	print_bench(t_stack *a, t_stack *b, double disorder, const char *strat);

void	simple_sort(t_stack *a, t_stack *b);
void	medium_sort(t_stack *a, t_stack *b);
void	complex_sort(t_stack *a, t_stack *b);
void	adaptive_sort(t_stack *a, t_stack *b);
void	run_sort(t_stack *a, t_stack *b, t_flags *f);


#endif