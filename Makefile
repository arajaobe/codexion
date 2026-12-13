NAME	= codexion

CC		= cc
CFLAGS	= -Wall -Wextra -Werror -pthread

HEADER	= include/main.h
SRC		= src/main.c \
		  src/parse.c \
		  src/setup.c \
		  src/run.c \
		  src/clock.c \
		  src/print.c \
		  src/line.c \
		  src/usb.c \
		  src/coder.c \
		  src/watcher.c
OBJ		= $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -I include -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
