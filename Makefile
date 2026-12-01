##
## EPITECH PROJECT, 2025
## Core Makefile
## File description:
## Makefile at the repository of the project
##

SRC = $(wildcard *.c)

OBJ = $(SRC:.c=.o)

NAME = my_ls

all:
	cd lib/my/ && make $@
	clang -o $(NAME) $(SRC) -I./include/ -L./lib/my -lmy

run_tests:
	@echo "\n=== Test 1: No arguments ==="
	@echo "my_ls:"
	@./$(NAME)
	@echo "\nls:"
	@ls
	@echo "\n=== Test 2: Current directory ==="
	@echo "my_ls .:"
	@./$(NAME) .
	@echo "\nls .:"
	@ls .
	@echo "\n=== Test 3: With -a flag (show hidden files) ==="
	@echo "my_ls -a:"
	@./$(NAME) -a
	@echo "\nls -a:"
	@ls -a
	@echo "\n=== Test 4: With -l flag (long listing) ==="
	@echo "my_ls -l:"
	@./$(NAME) -l
	@echo "\nls -l:"
	@ls -l
	@echo "\n=== Test 5: With -la flags ==="
	@echo "my_ls -la:"
	@./$(NAME) -la
	@echo "\nls -la:"
	@ls -la
	@echo "\n=== Test 6: Multiple directories ==="
	@echo "my_ls . lib:"
	@./$(NAME) . lib
	@echo "\nls . lib:"
	@ls . lib
	@echo "\n=== Test 7: With -t flag (sort by time) ==="
	@echo "my_ls -t:"
	@./$(NAME) -t
	@echo "\nls -t:"
	@ls -t
	@echo "\n=== Test 8: With -R flag (recursive) ==="
	@echo "my_ls -R lib:"
	@./$(NAME) -R lib
	@echo "\nls -R lib:"
	@ls -R lib
	@echo "\n=== Test 9: With -d flag (directory as file) ==="
	@echo "my_ls -d .:"
	@./$(NAME) -d .
	@echo "\nls -d .:"
	@ls -d .
	@echo "\n=== Test 10: Specific file ==="
	@echo "my_ls Makefile:"
	@./$(NAME) Makefile
	@echo "\nls Makefile:"
	@ls Makefile

debug:
	epiclang -o $(NAME) $(SRC) -I./include/ -L./lib/my -lmy -g3

fclean:
	cd lib/my/ && make fclean
	find -name '*~' -delete -o -name '#*#' -delete
	rm -f $(NAME)

clean:
	cd lib/my/ && make clean
	find -name '*~' -delete -o -name '#*#' -delete

re: fclean all

git:
	git add .
	git commit -m "$m"
	git push
	git status
