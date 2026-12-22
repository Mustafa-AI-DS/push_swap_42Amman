NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_SRC = libft/ft_atoi.c libft/ft_split.c libft/ft_strcmp.c
SRCS = main.c stack.c parse.c check_validity.c \
       swap.c push.c rotate.c reverse_rotate.c \
       ranks.c simple.c small_sort.c medium.c medium_helper.c complex.c \
       disorder.c adaptive.c bench.c bench_report.c run_sort.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT): $(LIBFT_SRC) $(LIBFT_DIR)/libft.h $(LIBFT_DIR)/Makefile
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c push_swap.h $(LIBFT_DIR)/libft.h Makefile
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
