#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

typedef void (*load_and_run_elf_t)(char **exe);
typedef void (*loader_cleanup_t)(void);

#define LOADER_LIB_NAME "lib_simpleloader.so"

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <path-to-32-bit-static-ELF-executable>\n", argv[0]);
        return 1;
    }
    printf("[Launcher] Loading %s ...\n", LOADER_LIB_NAME);

    void *handle = dlopen(LOADER_LIB_NAME, RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "[Launcher] dlopen failed: %s\n", dlerror());
        return 1;
    }

    dlerror();
    load_and_run_elf_t load_and_run_elf =
        (load_and_run_elf_t) dlsym(handle, "load_and_run_elf");
    char *err = dlerror();
    if (err != NULL) {
        fprintf(stderr, "[Launcher] dlsym(load_and_run_elf) failed: %s\n", err);
        dlclose(handle);
        return 1;
    }
    dlerror();
    loader_cleanup_t loader_cleanup =
        (loader_cleanup_t) dlsym(handle, "loader_cleanup");
    err = dlerror();
    if (err != NULL) {
        fprintf(stderr, "[Launcher] dlsym(loader_cleanup) failed: %s\n", err);
        dlclose(handle);
        return 1;
    }
    printf("[Launcher] Handing off to load_and_run_elf(\"%s\")\n\n", argv[1]);
    load_and_run_elf(argv);
    printf("\n[Launcher] Calling loader_cleanup()\n");
    loader_cleanup();
    
    dlclose(handle);
    return 0;
}
