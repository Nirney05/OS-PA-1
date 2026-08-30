CC     = gcc
CFLAGS = -m32 -no-pie -nostdlib

TARGET = factorial
SRCS   = factorial.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)