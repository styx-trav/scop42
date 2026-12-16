CC=g++
NAME=scop
CFLAGS=-Wall -Werror -Wextra
LIBS=-lGLU -lglut -lGL
SRC=main.cpp utils/aux.cpp classes/Manager.cpp classes/Object.cpp classes/Texture.cpp classes/Shaders.cpp utils/utils.cpp
INC=./includes

all: $(NAME)

$(NAME): $(SRC)
	$(CC) $(CFLAGS) -o $(NAME) $(SRC) $(LIBS) -I$(INC)

clean:
	rm -f $(NAME)

fclean:	clean

re: fclean all

config:
	bash ./config.sh 

.PHONY: all clean fclean re config
