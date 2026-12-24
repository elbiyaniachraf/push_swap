NAME = push_swap
CHECKER = checker
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS =	stack_init.c stack_utils.c free.c utils.c \
		disorder.c normalize.c counter.c bench.c flags.c \
		parsing.c parsing_utils.c op_push.c \
		op_reverse.c op_rotate.c \
		op_swap.c sort_adaptive.c \
		sort_complex.c sort_medium.c \
		sort_simple.c sort_small.c \
		sort_utils.c ft_split.c run.c

BONUS_SRCS = checker_bonus.c checker_utils_bonus.c \
			 gnl_bonus.c gnl_utils_bonus.c

MAIN = main.c

MAIN_OBJ = $(MAIN:.c=.o)
OBJ = $(SRCS:.c=.o)
BONUS_OBJ = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJ) $(MAIN_OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(MAIN_OBJ) -o $(NAME)

bonus: $(CHECKER)

$(CHECKER): $(OBJ) $(BONUS_OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(BONUS_OBJ) -o $(CHECKER)

%.o: %.c push_swap.h checker_bonus.h gnl_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BONUS_OBJ) $(MAIN_OBJ)

fclean: clean
	rm -f $(NAME) $(CHECKER)

re: fclean all

.PHONY: all clean fclean re bonus