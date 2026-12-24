CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude -Isrc
LDFLAGS = -lm

TARGET = program

SRCS = main.c $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean