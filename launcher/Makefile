CC      = gcc
CFLAGS  = -m32 -Wall -g
LDFLAGS = -ldl -Wl,-rpath,'$$ORIGIN'

BIN_DIR = ../bin
TARGET  = $(BIN_DIR)/launch

SRCS = launch.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS) ../bin/lib_simpleloader.so
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -I../loader -o $(TARGET) $(SRCS) \
		-L../bin -l_simpleloader $(LDFLAGS)

clean:
	rm -f $(TARGET)