NAME        = philo

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread

RM          = rm -f

SRCS        = dinner.c \
			  get_status.c \
			  init.c \
			  main.c \
			  monitoring.c \
			  parsing.c \
			  race.c \
			  sync.c \
			  utils.c \
			  utils_function.c

OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re