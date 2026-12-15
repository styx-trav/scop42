CC=g++
NAME=scop
CFLAGS=-Wall -Werror -Wextra
LIBS=-lGLU -lglut -lGL
SRC=main.cpp aux.cpp Manager.cpp Object.cpp Texture.cpp Shaders.cpp utils.cpp

all: $(NAME)

$(NAME): $(SRC)
	$(CC) $(CFLAGS) -o $(NAME) $(SRC) $(LIBS)

clean:
	rm -f $(NAME)

fclean:	clean

re: fclean all

.PHONY: all clean fclean re
