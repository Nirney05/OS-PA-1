Part B Report
1. Objective

The main objective of Part B is to create a simple 16-bit x86 bootloader, which executes through BIOS. This bootloader should be written in such a way that it can fit into one boot sector of size 512 bytes. Its main function is to show the message "Hello from my bootloader!" by using BIOS and then to shut down the CPU.

This bootloader, unlike other user-space programs, operates before the loading of the operating system, and thus it does not have any facility to use the printf() function. It uses BIOS interrupt services for showing characters.

2. Implementation

The bootloader is programmed using boot.asm by using 16-bit x86 assembly code. Here the message will be stored in a null-terminated string and the SI register points to its starting location. In each loop, the lodsb instruction takes the character into AL and automatically increments the SI.

Here the code determines if AL has the value 0 which determines that the string has ended.

For each character in the message, AH gets set to 0x0E, and int 0x10 instruction is called to make use of the BIOS teletype output service and display the character in AL. Once all characters are displayed, the bootloader executes cli and hlt and stays in an infinite loop.

The bootloader uses org 0x7c00 since the BIOS loads the boot sector in memory at address 0x7C00. The instruction times 510 - ($ - $$) db 0 fills the space left with zeroes and the instruction dw 0xaa55 puts in the necessary boot signature in the last two bytes to make the boot sector of size 512 bytes.

The bootloader is assembled using:

nasm -f bin boot.asm -o boot.bin

And then the bootloader is tested using QEMU:

qemu-system-i386 -fda boot.bin

3. Results

The bootloader code works on the QEMU emulator and shows the following:

Hello from my bootloader!

This is done by displaying each character individually via the BIOS teletype function call. After completing the display of the whole message, the CPU enters the HALT loop.

The size of the generated code is 512 bytes and includes the boot signature value 0x55AA in the last two bytes. A screenshot of the QEMU window with the displayed result needs to be provided.

4. Challenges Faced and How They Were Solved

One major problem was the fact that the bootloader runs before an operating system has started, meaning that standard C or operating system functions cannot be used. The solution to this problem was to use the BIOS interrupt int 0x10 with AH = 0x0E to output text.

Another major problem was the strict 512-byte limit on the boot sector. The times directive was used to make the code 510 bytes long, after which the 0x55AA two-byte boot signature was added.

The org 0x7c00 directive was also needed for addresses to be made relative to the address at which the BIOS loads the boot sector. The bootloader was tested using QEMU without any actual hardware.

5. Conclusions

Part B offered knowledge about the booting process prior to OS loading. In contrast with Part A, which runs under the Linux user space and loads an ELF binary file by hand, Part B interacts with the BIOS and CPU through 16-bit x86 assembly language.

In this section, the learner had the opportunity to work with the assembly commands, CPU registers, BIOS interrupts, the 0x7C00 boot code location, the 0x55AA boot signature, and the 512 bytes restriction of the boot sector. Both Part A and Part B show the various levels of software loading and execution process.