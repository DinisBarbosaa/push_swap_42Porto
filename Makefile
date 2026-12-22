# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/03 13:36:06 by dinis             #+#    #+#              #
#    Updated: 2026/12/18 14:38:16 by dinbarbo         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror -I.

SRCS = main.c \
	parsing/error_exit.c \
	parsing/ft_atol.c \
	parsing/ft_split.c \
	parsing/parse_args.c \
	parsing/parse_flags.c \
	parsing/parse_utils.c \
	operations/ops_push.c \
	operations/ops_reverse.c \
	operations/ops_rotate.c \
	operations/ops_swap.c \
	operations/push.c \
	operations/reverse_rotate.c \
	operations/rotate.c \
	operations/swap.c \
	stack/stack_check.c \
	stack/stack_utils.c \
	sorting/simple_sort.c \
	sorting/disorder.c \
	sorting/medium_sort.c \
	sorting/complex_sort.c \
	sorting/run_sort.c \
	bench/bench.c \
	bench/bench_utils.c \
	sorting/adaptive.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
