# CC = gcc
# CFLAGS = -Wall -Wextra -g

# cgram: compiler/main.c compiler/scanner.c compiler/parser.c \
#        compiler/semantic.c compiler/codegen.c
# 	$(CC) $(CFLAGS) -o cgram $^

# Usage:
#   make cgram           build the compiler
#   ./cgram chart.gram   produces chart.c
#   gcc chart.c runtime/*.c -lm -o chart
#   ./chart              produces output.svg


# ++++++++++++++++++++++++++++++++++++++++++++++++++
# Makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = test_scanner

SRCS = compiler/main.c compiler/scanner.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)