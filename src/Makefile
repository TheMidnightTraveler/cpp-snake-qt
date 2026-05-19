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
SNAKE_CLI = snake_cli
SNAKE_SRC = $(SNAKE_DIR)coordinate.cpp \
			$(SNAKE_DIR)snake_model.cpp \
			$(SNAKE_DIR)game_model.cpp \
			$(SNAKE_DIR)snake_controller.cpp

TETRIS_DIR = brick_game/tetris/
TETRIS_OBJS = $(TETRIS_DIR)api.o $(TETRIS_DIR)backend.o
TETRIS_CLI = tetris_cli

BUILD_DIR = build
INSTALL_DIR = $(HOME)/.local/bin
CURRENT_DIR = $(shell pwd)

DIST_DIR = brick_game-2.0
DIST_FILE = $(DIST_DIR).tar.gz

TEST_DIR = tests
TEST_SRC = $(TEST_DIR)/snake_test.cpp
TEST_BIN = $(BUILD_DIR)/test
GTEST_FLAGS = -lgtest -lgtest_main -lpthread
COV_FLAGS = --coverage

.PHONY: all install uninstall clean dvi dist test rebuild desktop

all: $(BUILD_DIR)/$(SNAKE_CLI) $(BUILD_DIR)/$(TETRIS_CLI) desktop

install: all
	mkdir -p $(INSTALL_DIR)
	cp $(BUILD_DIR)/$(SNAKE_CLI) $(INSTALL_DIR)
	cp $(BUILD_DIR)/$(TETRIS_CLI) $(INSTALL_DIR)
	@if [ -f $(BUILD_DIR)/desktop ]; then cp $(BUILD_DIR)/desktop $(INSTALL_DIR); fi
	

uninstall:
	rm -f $(INSTALL_DIR)/$(SNAKE_CLI) 
	rm -f $(INSTALL_DIR)/$(TETRIS_CLI) 
	rm -f $(INSTALL_DIR)/desktop 
	rm -f $(CURRENT_DIR)/save.txt
	rm -f $(CURRENT_DIR)/snake_save.txt

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(SNAKE_OBJS) $(TETRIS_OBJS) gui/cli/main.o gui/cli/frontend.o
	rm -f libsnake.a
	@if [ -f gui/desktop/Makefile ]; then $(MAKE) -C gui/desktop distclean; fi

dvi:
	doxygen

dist: clean
	mkdir -p $(DIST_DIR)
	cp -r brick_game gui include Makefile $(DIST_DIR)
	tar -czf $(DIST_FILE) $(DIST_DIR)
	rm -rf $(DIST_DIR)

test: | $(BUILD_DIR)
	$(CXX) $(CXX_FLAGS) -I$(SNAKE_DIR) $(TEST_SRC) $(SNAKE_SRC) -o $(TEST_BIN) $(GTEST_FLAGS) $(COV_FLAGS)
	./$(TEST_BIN)

rebuild: clean all

gcov_report: test
	lcov -t "snake" -o $(BUILD_DIR)/coverage.info -c -d $(BUILD_DIR) --ignore-errors inconsistent,mismatch
	lcov --remove $(BUILD_DIR)/coverage.info '/usr/*' '*/gtest/*' '*/tests/*' -o $(BUILD_DIR)/coverage.info --ignore-errors unused,unused
	genhtml -o $(BUILD_DIR)/report $(BUILD_DIR)/coverage.info
	rm -f $(BUILD_DIR)/*.g* $(BUILD_DIR)/coverage.info

brick_game/snake/%.o: brick_game/snake/%.cpp
	$(CXX) $(CXX_FLAGS) -c $< -o $@

libsnake.a: $(SNAKE_OBJS)
	ar rcs $@ $^

gui/cli/%.o: gui/cli/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(SNAKE_CLI): gui/cli/main.o gui/cli/frontend.o libsnake.a | $(BUILD_DIR)
	$(CXX) $^ -o $@ -lncurses

brick_game/tetris/%.o: brick_game/tetris/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TETRIS_CLI): gui/cli/main.o gui/cli/frontend.o $(TETRIS_OBJS) | $(BUILD_DIR)
	$(CC) $^ -o $@ -lncurses

desktop:
	@if which qmake6 > /dev/null 2>&1; then \
		cd gui/desktop && qmake6 && $(MAKE); \
	else \
		echo "Qt not found, skipping desktop"; \
	fi

$(BUILD_DIR):
	mkdir -p $@
