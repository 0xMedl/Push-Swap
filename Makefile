NAME		= push_swap
NAME2		= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
HEADER		= push_swap.h

SRCS		= main.c parse.c list.c stack_ops.c stack_push.c ops_swap_push.c \
			  ops_rot.c ops_rrot.c rank.c stack_find.c moves_to.c utils.c \
			  bench.c strategy.c simple.c chunk.c sort_small.c radix.c out.c

OBJS		= $(SRCS:.c=.o)

OBJS_COMMON	= parse.o list.o stack_ops.o stack_push.o ops_swap_push.o \
			  ops_rot.o ops_rrot.o utils.o stack_find.o rank.o

all: $(NAME)

bonus: all $(NAME2)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(NAME2): $(OBJS_COMMON) checker_bonus.o
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) checker_bonus.o

fclean: clean
	rm -f $(NAME) $(NAME2)

re: fclean all

.PHONY: all bonus clean fclean re