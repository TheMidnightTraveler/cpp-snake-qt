INC_DIR = include
CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -Werror -I$(INC_DIR)
CXX_FLAGS = -std=c++20 -Wall -Wextra -Werror -I$(INC_DIR)

SNAKE_DIR = brick_game/snake/
SNAKE_OBJS =	$(SNAKE_DIR)coordinate.o\
				$(SNAKE_DIR)snake_model.o\
				$(SNAKE_DIR)game_model.o\
				$(SNAKE_DIR)snake_controller.o\
				$(SNAKE_DIR)snake_api.o

TETRIS_DIR = brick_game/tetris/
TETRIS_OBJS = $(TETRIS_DIR)api.o $(TETRIS_DIR)backend.o

all: snake_cli tetris_cli

install:

unistall:

clean:
	rm -f $(SNAKE_OBJS) $(TETRIS_OBJS) gui/cli/main.o gui/cli/frontend.o
	rm -f libsnake.a snake_cli tetric_cli

dvi:

dist:

test:

rebuild: clean all

brick_game/snake/%.o: brick_game/snake/%.cpp
	$(CXX) $(CXX_FLAGS) -c $< -o $@

libsnake.a: $(SNAKE_OBJS)
	ar rcs $@ $^

gui/cli/%.o: gui/cli/%.c
	$(CC) $(CFLAGS) -c $< -o $@

snake_cli: gui/cli/main.o gui/cli/frontend.o libsnake.a 
	$(CXX) $^ -o $@ -lncurses

brick_game/tetris/%.o: brick_game/tetris/%.c
	$(CC) $(CFLAGS) -c $< -o $@

tetris_cli: gui/cli/main.o gui/cli/frontend.o $(TETRIS_OBJS)
	$(CC) $^ -o $@ -lncurses


