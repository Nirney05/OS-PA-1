#define _FILE_OFFSET_BITS 64
#include "loader.h"
#include <sys/stat.h>

Elf32_Ehdr *ehdr;
Elf32_Phdr *phdr;
int fd;

static void  *g_file_bytes    = NULL;
static void  *g_exec_mem      = NULL;
static size_t g_exec_mem_size = 0;

static void *read_whole_file_into_memory(const char *path) {
    printf("[Step 1] Opening file: %s\n", path);
    fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    struct stat file_info;
    if (fstat(fd, &file_info) < 0) {
        perror("fstat");
        exit(1);
    }
    long file_size = file_info.st_size;
    printf("[Step 1] File size is %ld bytes\n", file_size);

    void *buffer = malloc(file_size);
    if (buffer == NULL) {
        fprintf(stderr, "[Step 1] malloc failed, out of memory?\n");
        exit(1);
    }

    ssize_t bytes_read = read(fd, buffer, file_size);
    if (bytes_read != file_size) {
        fprintf(stderr, "[Step 1] Could not read the whole file (short read)\n");
        exit(1);
    }

    printf("[Step 1] Successfully read the entire file into memory\n\n");
    return buffer;
}
static Elf32_Ehdr *validate_elf_header(void *file_bytes) {
    printf("[Step 2] Validating ELF header...\n");
    ehdr = (Elf32_Ehdr *) file_bytes;

    if (memcmp(ehdr->e_ident, ELFMAG, SELFMAG) != 0) {
        fprintf(stderr, "[Step 2] ERROR: this is not a valid ELF file\n");
        exit(1);
    }
    printf("[Step 2]   - Magic number OK, this is an ELF file\n");

    if (ehdr->e_ident[EI_CLASS] != ELFCLASS32) {
        fprintf(stderr, "[Step 2] ERROR: only 32-bit ELF files are supported\n");
        exit(1);
    }
    printf("[Step 2]   - It is 32-bit\n");

    if (ehdr->e_type != ET_EXEC) {
        fprintf(stderr, "[Step 2] ERROR: only static executables (ET_EXEC) are supported\n");
        exit(1);
    }
    printf("[Step 2]   - It is a static executable (ET_EXEC)\n");

    printf("[Step 2]   - Program's entry point address is 0x%x\n\n", ehdr->e_entry);
    return ehdr;
}

static Elf32_Phdr *find_segment_with_entry_point(void *file_bytes, Elf32_Ehdr *header) {
    printf("[Step 3] Scanning program headers to find the entry point's segment...\n");
    phdr = (Elf32_Phdr *) ((char *) file_bytes + header->e_phoff);

    int segment_count = header->e_phnum;
    printf("[Step 3]   - There are %d segments in this file\n", segment_count);

    for (int i = 0; i < segment_count; i++) {
        Elf32_Phdr *segment = &phdr[i];

        if (segment->p_type != PT_LOAD) {
            continue;
        }

        Elf32_Addr segment_start = segment->p_vaddr;
        Elf32_Addr segment_end   = segment->p_vaddr + segment->p_memsz;

        if (header->e_entry >= segment_start && header->e_entry < segment_end) {
            printf("[Step 3]   - Found it! Segment #%d contains the entry point\n", i);
            printf("[Step 3]     file offset = 0x%x, size in file = %u bytes\n",
                   segment->p_offset, segment->p_filesz);
            printf("[Step 3]     wants memory address = 0x%x, size in memory = %u bytes\n\n",
                   segment->p_vaddr, segment->p_memsz);
            return segment;
        }
    }

    fprintf(stderr, "[Step 3] ERROR: no segment contains the entry point\n");
    exit(1);
}

static void *load_segment_into_memory(void *file_bytes, Elf32_Phdr *segment) {

    printf("[Step 4] Allocating executable memory and copying segment in...\n");
    g_exec_mem_size = segment->p_memsz;
    g_exec_mem = mmap(
        NULL,
        g_exec_mem_size,
        PROT_READ | PROT_WRITE | PROT_EXEC,
        MAP_ANONYMOUS | MAP_PRIVATE,
        -1,
        0
    );

    if (g_exec_mem == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }
    printf("[Step 4]   - mmap gave us memory at address %p\n", g_exec_mem);
    memset(g_exec_mem, 0, g_exec_mem_size);
    memcpy(
        g_exec_mem,
        (char *) file_bytes + segment->p_offset,
        segment->p_filesz
    );
    printf("[Step 4]   - Copied %u bytes of code/data into our new memory block\n\n",
           segment->p_filesz);
    return g_exec_mem;
}

static void jump_to_entry_point(void *exec_mem, Elf32_Ehdr *header, Elf32_Phdr *segment) {

    printf("[Step 5] Computing the entry point's real address in our memory...\n");

    Elf32_Addr distance_into_segment = header->e_entry - segment->p_vaddr;
    void *entry_address = (char *) exec_mem + distance_into_segment;
    printf("[Step 5]   - Entry point is at address %p in our memory\n\n", entry_address);
    typedef int (*start_func_t)(void);
    start_func_t _start = (start_func_t) entry_address;
    printf("[Step 6] Jumping into the loaded program's _start now...\n");
    printf("---------------------------------------------------\n");
    int result = _start();
    printf("---------------------------------------------------\n");
    printf("User _start return value = %d\n", result);
}

void load_and_run_elf(char** exe) {
    const char *path = exe[1];
    void *file_bytes = read_whole_file_into_memory(path);
    g_file_bytes = file_bytes;
    Elf32_Ehdr *header  = validate_elf_header(file_bytes);
    Elf32_Phdr *segment = find_segment_with_entry_point(file_bytes, header);
    void       *exec_mem = load_segment_into_memory(file_bytes, segment);
    jump_to_entry_point(exec_mem, header, segment);
}

void loader_cleanup() {
    if (g_file_bytes != NULL) {
        free(g_file_bytes);
        g_file_bytes = NULL;
    }
    if (g_exec_mem != NULL) {
        munmap(g_exec_mem, g_exec_mem_size);
        g_exec_mem = NULL;
    }
    if (fd >= 0) {
        close(fd);
        fd = -1;
    }
}
