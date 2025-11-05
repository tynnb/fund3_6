CC = gcc
CFLAGS = -Wall -Werror -Wextra -pedantic -fsanitize=address -std=c99 -g
LDFLAGS = -fsanitize=address

PROGRAM = main
TEST_PROGRAM = tests

SOURCES = main.c funcs.c
TEST_SOURCES = test.c funcs.c

OBJECTS = $(SOURCES:.c=.o)
TEST_OBJECTS = $(TEST_SOURCES:.c=.o)

all: $(PROGRAM) $(TEST_PROGRAM)

$(PROGRAM): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $(PROGRAM) $(OBJECTS)

$(TEST_PROGRAM): $(TEST_OBJECTS)
	$(CC) $(LDFLAGS) -o $(TEST_PROGRAM) $(TEST_OBJECTS)

main.o: main.c funcs.h
	$(CC) $(CFLAGS) -c main.c

funcs.o: funcs.c funcs.h
	$(CC) $(CFLAGS) -c funcs.c

test_brackets.o: test.c funcs.h
	$(CC) $(CFLAGS) -c test.c

test: $(TEST_PROGRAM)
	@echo "=== Running bracket checking tests ==="
	./$(TEST_PROGRAM)
	@echo ""

run: $(PROGRAM)
	@echo "=== Running bracket checker ==="
	./$(PROGRAM)
	@echo ""

debug: $(PROGRAM)
	valgrind --leak-check=full --track-origins=yes ./$(PROGRAM)

debug-test: $(TEST_PROGRAM)
	valgrind --leak-check=full --track-origins=yes ./$(TEST_PROGRAM)

fast:
	$(CC) -Wall -std=c99 -o $(PROGRAM) main.c funcs.c
	$(CC) -Wall -std=c99 -o $(TEST_PROGRAM) test.c funcs.c

clean:
	rm -f $(PROGRAM) $(TEST_PROGRAM) *.o

format:
	clang-format -i *.c *.h

help:
	@echo "Доступные команды:"
	@echo "  all         - собрать все программы"
	@echo "  test        - запустить unit-тесты для проверки скобок"
	@echo "  run         - запустить интерактивную программу проверки скобок"
	@echo "  debug       - запустить программу с valgrind"
	@echo "  debug-test  - запустить тесты с valgrind"
	@echo "  fast        - быстрая компиляция без sanitizers"
	@echo "  clean       - удалить скомпилированные файлы"
	@echo "  format      - отформатировать код"
	@echo "  help        - показать эту справку"

.PHONY: all test run debug debug-test fast clean format help