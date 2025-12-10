# Compilador
CC = cc

# Flags de compilación
CFLAGS = -Wall -Wextra -Werror -pthread

# Nombre del ejecutable
NAME = philo

# Archivos fuente
SRCS = main.c utils.c args.c routine.c checkers.c

# Archivos objeto
OBJS = $(SRCS:.c=.o)

# Regla por defecto
all: $(NAME)

# Compilar el ejecutable
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

# Compilar archivos .c a .o
%.o: %.c philo.h
	$(CC) $(CFLAGS) -c $< -o $@

# Limpiar objetos
clean:
	rm -f $(OBJS)

# Limpiar todo
fclean: clean
	rm -f $(NAME)

# Recompilar todo
re: fclean all

.PHONY: all clean fclean re
