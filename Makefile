# Makefile

NAME = sokoban

SRCS = main.c \
	map.c \
	position.c \
	move.c \
	game.c

all: $(NAME)

$(NAME): $(SRCS)
	gcc -Wall -Wextra -std=c99 $(SRCS) -o $(NAME) -lm

fclean:
	rm -f $(NAME) end.txt

re: fclean all