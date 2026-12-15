CC = cc
FLAGS = -Wall -Wextra -Werror -pthread

NAME = philosophers

SRC = ./src/

SOURCES = \
			$(SRC)main.c \
			$(SRC)table.c $(SRC)parser.c $(SRC)monitor.c $(SRC)fork.c \
			$(SRC)actions.c $(SRC)threading.c $(SRC)queue.c $(SRC)timer.c \
			$(SRC)queue_heap.c $(SRC)philosopher.c $(SRC)race_protection.c

OBJECTS = $(SOURCES:.c=.o)

%.o: %.c
	$(CC) $(FLAGS) -c $< -o $@

$(NAME): $(OBJECTS)
	$(CC) $(FLAGS) -o $(NAME) $(OBJECTS)

all: $(NAME)

clean:
	rm -rf $(OBJECTS)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
