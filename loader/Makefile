# 
# loader/Makefile
# 
# Builds loader.c into a SHARED LIBRARY (lib_simpleloader.so), not a
# standalone executable -- the launcher dlopen()s this .so at runtime
# and calls load_and_run_elf() / loader_cleanup() from it.
#
#   -m32     : build a 32-bit .so, since loader.c only understands
#              32-bit (Elf32_*) ELF files
#   -fPIC    : "position independent code" -- required for anything
#              going into a shared library
#   -shared  : tells gcc to produce a .so instead of an executable
# 


CC      = gcc
CFLAGS  = -m32 -Wall -fPIC -g
LDFLAGS = -shared

BIN_DIR = ../bin
TARGET  = $(BIN_DIR)/lib_simpleloader.so

SRCS = loader.c
HDRS = loader.h

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)
