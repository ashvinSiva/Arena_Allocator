CC = clang
CFLAGS = -Wall -Wextra -g
SRCS = arena_alloc.c test.c
TARGET = test_arena

$(TARGET): $(SRCS)
	$(CC) $(CLFAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

debug: $(SRCS)
	$(CC) $(CFLAGS) -fsanitize=address -o $(TARGET)_asan $(SRCS)
	./$(TARGET)_asan

leaks: $(TARGET)
	leaks --atExit -- ./$(TARGET)

clean: 
	rm -f $(TARGET) $(TARGET)_asan *.o

.PHONY: run debug leaks clean

