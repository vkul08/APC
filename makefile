
CC = gcc
CFLAGS = -Wall -Wextra

TARGET = apc

OBJS = $(SRCS:.c=.o)

SRCS = main.c validate.c create_list.c insert_first.c insert_last.c \
       add.c sub.c mul.c div.c mod.c print_list.c

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
