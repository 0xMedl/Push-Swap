NAME = push_swap
CC = cc
CFLAGS = -Wall -Werror -Wextra
HEADER = push_swap.h
SRCS = main.c parse.c list.c stack_ops.c stack_push.c ops_swap_push.c \
	ops_rot.c ops_rrot.c rank.c stack_find.c moves_to.c utils.c  \
	bench.c strategy.c simple.c  chunk.c sort_small.c radix.c out.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -rf $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
