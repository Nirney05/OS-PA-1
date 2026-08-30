# =====================================================================
# boot/Makefile (optional)
# =====================================================================
# Assembles boot.asm into a flat 512-byte raw binary boot sector.
# Requires nasm (sudo apt install nasm).
#
# To actually run/test it (requires qemu):
#   qemu-system-i386 -drive format=raw,file=../bin/boot.bin
# =====================================================================

ASM = nasm
ASMFLAGS = -f bin

BIN_DIR = ../bin
TARGET  = $(BIN_DIR)/boot.bin

SRCS = boot.asm

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRCS)
	mkdir -p $(BIN_DIR)
	$(ASM) $(ASMFLAGS) $(SRCS) -o $(TARGET)

run: all
	qemu-system-i386 -drive format=raw,file=$(TARGET)

clean:
	rm -f $(TARGET)
