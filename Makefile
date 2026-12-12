CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = programa
OBJS = main-team-1.o functions-team-1.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lm

main-team-1.o: main-team-1.c functions-team-1.h
	$(CC) $(CFLAGS) -c main-team-1.c

functions-team-1.o: functions-team-1.c functions-team-1.h
	$(CC) $(CFLAGS) -c functions-team-1.c

doc:
	doxygen Doxyfile

test: $(TARGET)
	sh testes.sh

clean:
	rm -f $(OBJS) $(TARGET)
	rm -rf html

.PHONY: all clean

