CC=g++
NAME=scop
B_NAME=scop_bonus
CFLAGS=-Wall -Werror -Wextra
LIBS=-lGLU -lglut -lGL
SRC=main.cpp utils/aux.cpp classes/Manager.cpp classes/Object.cpp classes/Texture.cpp classes/Shaders.cpp utils/utils.cpp
B_SRC=main_bonus.cpp bonus/aux.cpp bonus/Manager.cpp bonus/Object.cpp classes/Texture.cpp classes/Shaders.cpp utils/utils.cpp
INC=./includes

all: $(NAME)

$(NAME): $(SRC)
	$(CC) $(CFLAGS) -o $(NAME) $(SRC) $(LIBS) -I$(INC)

bonus:	$(B_SRC)
	$(CC) $(CFLAGS) -o $(B_NAME) $(B_SRC) $(LIBS) -I$(INC)

clean:
	rm -f $(NAME)

bonus_clean:
	rm -f $(B_NAME)

fclean:	clean bonus_clean

re: clean all

bonus_re: bonus_clean bonus

config:
	bash ./config.sh 

.PHONY: all clean fclean re config bonus
