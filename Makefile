SRCS = main.c utils.c parsing.c safe_threading.c init_data.c philosophy_routines.c philosophy_start.c cleanup.c
OBJS = $(SRCS:.c=.o)
NAME = philo
CC = cc
RM = rm -rf
CFLAGS = -Wall -Wextra -Werror 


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