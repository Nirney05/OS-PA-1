Design Document — Simple ELF Loader (PA-1)
1. Overview

The current assignment involves development of a simple user space ELF loader that will be used to load 32-bit statically-linked Linux binaries. The loader manually loads the executable into memory, parses the ELF and program headers to find the loadable section containing the entry point, maps the memory for that section, copies it into memory, calculates the true address of the entry point, and then jumps to it. The loader does not use execve or external libraries such as libelf.

The loading and execution of an ELF involves analyzing the executable, understanding the ELF headers, loading the necessary content into memory, and executing it from the ELF entry point. Usually, this is the job of the operating system, which analyzes the executable, maps memory, loads the code and data, performs relocation and dynamic linking when required, sets up the environment, and passes control to the entry point.

2. Component architecture

There are three major components: loader/, launcher/, and test/. Loader/ holds the implementation of ELF loading, launcher/ holds the launching program, and test/ holds the testing executable.

The file loader/loader.h contains the public API of loader, including load_and_run_elf() and loader_cleanup(). The loader/loader.c file contains the logic for loading ELF files and is built as a shared library called lib_simpleloader.so. The launcher/launch.c file contains the launcher program and uses dlopen() to open the shared library and dlsym() to retrieve the required functions. The test executable such as factorial is built as a 32-bit static-linked executable and is provided as a command-line argument to the launcher.

Launcher and loader are separated so that the launcher does not need to contain the implementation of the ELF loader. The launcher only needs to know the public API provided by the loader. This allows changes in the loader implementation to be made without changing the launcher.

3. Steps to load the ELF file

3.1 Reading the file

The first step is to read the entire file into memory. The executable is opened using open() for reading, and its size is determined using fstat(). A buffer is allocated using malloc() and the file is then read completely using read().

3.2 Validating the ELF header

The start of the buffer is considered an Elf32_Ehdr structure. First, the loader validates the ELF magic number. A valid ELF file should contain 0x7F, E, L, and F at the beginning.

Next, the loader checks the ELF class with e_ident[EI_CLASS] and makes sure that it is ELFCLASS32. The loader also checks the e_type field and makes sure that it is ET_EXEC. This limits the implementation to normal 32-bit executable ELF files.

3.3 Determining the segment of the entry point

After validation of the ELF header, the loader determines the program header table. The e_phoff member contains the offset of the program header table, and e_phnum denotes the number of program header entries.

A program header entry defines how a specific part of the ELF executable should be handled during loading. The loader is interested in entries marked as PT_LOAD, which describe loadable segments.

The e_entry member contains the virtual address at which execution should start. For each PT_LOAD segment, the loader checks whether the condition p_vaddr <= e_entry < p_vaddr + p_memsz is fulfilled. If such a segment is found, it is considered to contain the entry point.

The program loads only this one segment because the assignment uses a simple test program and is meant to demonstrate the principle of ELF loading. This is also a limitation because a general ELF executable might contain several PT_LOAD segments. A full ELF loader would load all required loadable segments.

3.4 Memory mapping and segment copying

Once the correct PT_LOAD segment has been found, the loader uses mmap() to allocate memory. The memory is mapped with PROT_READ | PROT_WRITE | PROT_EXEC permission, allowing the loader to copy the executable into memory and allowing the CPU to read and execute the code. MAP_ANONYMOUS | MAP_PRIVATE is used because the loader manually copies the file content into the allocated memory.

The amount of memory allocated depends on p_memsz. The loader first fills the memory with zeroes using memset() and then copies p_filesz bytes starting from the p_offset position within the ELF file.

p_filesz indicates the number of bytes that the segment takes up in the file, while p_memsz indicates the number of bytes it should take up in memory. p_memsz may be greater than p_filesz because the extra memory is expected to start with zeroes, such as in the .bss section.

3.5 Calculating the offset and jumping to the entry point

It is impossible to jump directly to e_entry because mmap() can load the segment at a different memory address.

The loader calculates the offset between e_entry and the beginning of the segment using e_entry - p_vaddr. It then adds this offset to the memory address returned by mmap(). Therefore:

entry_address = exec_mem + (e_entry - p_vaddr)

For example, if e_entry is 0x08049100 and p_vaddr is 0x08049000, the offset is 0x100. If the segment is loaded at a different address, the loader adds 0x100 to that address to calculate the actual entry point.

The address is converted into a function pointer of type int (*)(void), and the function is called. Control then passes to the _start function of the loaded executable.

4. Design Decisions and Tradeoffs

One important design decision is to map only the PT_LOAD segment containing the entry point instead of mapping all of them. This keeps the implementation simple and works for the small test executable. The trade-off is that an executable requiring another PT_LOAD segment may not work correctly.

Another design decision is to use a single mmap call with PROT_READ | PROT_WRITE | PROT_EXEC flags. This simplifies the implementation because the loader does not need multiple memory mappings with different permissions. However, this is less secure and precise than a real ELF loader.

The loader also treats the ELF _start as a normal C function with the signature int (*)(void). This makes it easy to jump to the loaded program and return a result. However, a genuine Linux process entry point is not normally a typical C function and follows ABI and process initialization rules.

5. Testing

For testing purposes, there is a statically-linked 32-bit factorial executable that serves as the main test. It is launched using the launcher with a command such as:

```bash
bin/launch test/factorial
```

The test covers opening and reading the executable, verifying the ELF header, finding the program header table, determining the proper PT_LOAD section, allocating and copying memory, calculating the entry point, and transferring control to the program.

The loader also handles several error cases, including an invalid file or missing ELF magic number, a 64-bit ELF executable, an invalid executable type, and no PT_LOAD section covering the entry point. The loader also checks failures from open(), fstat(), read(), malloc(), and mmap().

The final submission should include the test commands and their corresponding outputs to show that the loader executed the program correctly.

6. Known Limitations

The SimpleLoader is an oversimplified ELF loader and does not cover all features of a real operating system loader. It supports only 32-bit ELF files and only works with ET_EXEC.

The loader does not support ET_DYN, dynamic linking, or loading shared libraries. It also does not process relocation tables and assumes that the executable can run using the addresses and layout supplied in the ELF file.

Only one PT_LOAD segment containing the entry point is mapped. More complicated executables requiring several segments might not work properly.

The loader maps the chosen segment with read, write, and execution permissions at once, which does not reflect the actual memory protection used by an operating system. It also does not implement the complete Linux process initialization mechanism. The _start function is treated as a simple C function that returns an integer.
