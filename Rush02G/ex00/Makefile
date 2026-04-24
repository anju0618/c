NAME		= rush-02
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS        = main.c getdict.c set_dict.c char_add.c char_mul.c \
              char_div.c sort_dict.c logic.c utils.c string.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
		$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re